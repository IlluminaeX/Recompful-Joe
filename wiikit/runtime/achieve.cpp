// wiikit runtime — RetroAchievements. See achieve.h.
#include "achieve.h"
#include "rt.h"
#include <SDL3/SDL.h>
#include <atomic>
#include <chrono>
#include <cstdio>
#include <cstring>
#include <fstream>
#include <iostream>
#include <mutex>
#include <set>
#include <string>

extern "C" {
#include "rl_achievements.h"
#include "rl_retroachievements.h"
#include "rc_hash.h"
#include "rc_consoles.h"
}

namespace {
std::mutex qmu;
std::vector<std::string> queued;
bool running = false;        // RetroAchievements on
bool launcher_on = false;    // the Recomp Achievements channel (harmless outside RecompLauncher)
std::vector<AchToast> toasts;
std::string last_failure, g_dir, g_hash, g_ver, g_msg;
std::atomic<int> cli_result{0};     // 1 signed in, -1 failed (command-line login)

double now_s() { return (double)SDL_GetTicks() / 1000.0; }

uint32_t read_ram(uint32_t address, uint8_t* buf, uint32_t n, void*) {
    constexpr uint32_t kRam = 24u * 1024 * 1024;           // the GameCube's main memory
    if (address >= kRam) return 0;
    if (address + n > kRam) n = kRam - address;
    std::memcpy(buf, host(virt(address)), n);
    return n;
}

void on_notice(const rl_ra_notice_t* n, void*) {
    switch (n->kind) {
    case RL_RA_NOTICE_SIGNED_IN: cli_result = 1; break;
    case RL_RA_NOTICE_SIGN_IN_FAILED: last_failure = n->text; cli_result = -1; break;
    default: break;
    }
    if (n->kind == RL_RA_NOTICE_SIGNED_IN || n->kind == RL_RA_NOTICE_SIGN_IN_FAILED || n->kind == RL_RA_NOTICE_SIGN_IN_AGAIN || n->kind == RL_RA_NOTICE_GAME_NOT_FOUND) g_msg = n->text;
    rt_log("retroachievements: %s - %s", n->title, n->text);
    if (n->kind == RL_RA_NOTICE_PROGRESS_HIDE || n->kind == RL_RA_NOTICE_CHALLENGE_HIDE || n->kind == RL_RA_NOTICE_CHALLENGE_SHOW ||
        n->kind == RL_RA_NOTICE_PROGRESS)
        return;                                                   // corner popups are not drawn
    AchToast t;
    t.title = n->title; t.text = n->text; t.points = n->points;
    t.kind_unlock = n->kind == RL_RA_NOTICE_UNLOCK || n->kind == RL_RA_NOTICE_COMPLETED;
    t.until = now_s() + (t.kind_unlock ? 6.0 : 4.0);
    toasts.push_back(std::move(t));
}

std::string read_line_file(const std::string& path) {
    std::ifstream f(path);
    std::string s;
    std::getline(f, s);
    while (!s.empty() && (s.back() == '\r' || s.back() == ' ')) s.pop_back();
    return s;
}
}  // namespace

void achieve_init(const std::string& data_dir, const std::string& hash_file, const std::string& version) {
    if (launcher_on) return;
    g_dir = data_dir; g_hash = hash_file; g_ver = version;
    rl_ach_set_info("recompful-joe", version.c_str());   // does nothing unless RecompLauncher started the game
    rl_ach_init("gc", read_ram, nullptr);
    launcher_on = true;
}

void achieve_ra_enable() {
    if (running || !launcher_on) return;
    rl_ra_set_data_dir(g_dir.c_str());
    rl_ra_on_notice(on_notice, nullptr);
    if (!rl_ra_enable("RecompfulJoe", g_ver.c_str())) { rt_log("retroachievements: not available in this build"); return; }
    std::string h = read_line_file(g_hash);
    if (h.size() == 32) rl_ra_load_game_hash(h.c_str());
    else rt_log("retroachievements: no game hash yet (data/ra.hash); build the game from the disc image again");
    running = true;
}

void achieve_login(const std::string& user, const std::string& password) {
    if (!running) return;
    last_failure.clear();
    rl_ra_login(user.c_str(), password.c_str());
}

// events can come from the emulation threads; the library is driven from the present thread, so they wait in a queue
void achieve_event(const char* name) {
    if (!launcher_on) return;
    std::lock_guard<std::mutex> lk(qmu);
    static std::set<std::string> seen;   // each name once per session: the disc is re-read all the time
    if (name[0] == 0x21 || seen.insert(name).second) queued.push_back(name);
}
void achieve_save_loaded() { achieve_event("!save_loaded"); }

void achieve_disc_file(const std::string& path) {   // first read of a disc file: the events RecompLauncher's list can use
    if (!launcher_on) return;
    size_t slash = path.find_last_of("/\\");
    std::string n = slash == std::string::npos ? path : path.substr(slash + 1);
    std::string dir = slash == std::string::npos ? "" : path.substr(0, slash);
    size_t ds = dir.find_last_of("/\\");
    std::string d = ds == std::string::npos ? dir : dir.substr(ds + 1);
    size_t dot = n.find('.');
    std::string stem = dot == std::string::npos ? n : n.substr(0, dot);
    if (d == "movie") achieve_event(("movie_" + stem).c_str());
    else if (d == "data" && stem.size() == 5 && stem[0] == 's' && stem[1] == 't') achieve_event(("stage_" + stem).c_str());
}

void achieve_frame() {
    if (!launcher_on) return;
    std::vector<std::string> q;
    { std::lock_guard<std::mutex> lk(qmu); q.swap(queued); }
    for (auto& n : q) { if (n == "!save_loaded") rl_ach_save_loaded(); else rl_ach_event(n.c_str()); }
    rl_ach_frame();
}
void achieve_stop() { if (running) { rl_ra_shutdown(); running = false; } if (launcher_on) { rl_ach_shutdown(); launcher_on = false; } }
bool achieve_running() { return running; }
int achieve_status() { return running ? rl_ra_status() : 0; }
std::string achieve_user() { return running ? rl_ra_user() : ""; }
std::string achieve_game() { return running ? rl_ra_game_title() : ""; }
std::vector<AchToast>& achieve_toasts() { return toasts; }
void achieve_signout() { if (running) rl_ra_logout(); }
std::string achieve_message() { return g_msg; }

// ---- command-line tools --------------------------------------------------------------------------
int achieve_cli_hash(const std::string& disc_path, const std::string& out_file) {
    char hash[33] = {};
    auto say = [](const char* m) { std::printf("ra-hash: %s\n", m); };
    rc_hash_init_error_message_callback(say);
    rc_hash_init_verbose_message_callback(say);
    if (!rc_hash_generate_from_file(hash, RC_CONSOLE_GAMECUBE, disc_path.c_str())) {
        std::printf("ra-hash: cannot hash this disc image (only .iso / .gcm files can be)\n");
        return 1;
    }
    std::ofstream(out_file, std::ios::trunc) << hash << "\n";
    std::printf("ra-hash: done\n");
    return 0;
}

static int ra_cli_wait(int want_status_ok) {
    auto t0 = std::chrono::steady_clock::now();
    while (std::chrono::duration<double>(std::chrono::steady_clock::now() - t0).count() < 20.0) {
        rl_ach_frame();
        if (cli_result != 0) break;
        SDL_Delay(100);
    }
    (void)want_status_ok;
    return cli_result;
}

int achieve_cli_login(const std::string& data_dir, const std::string& version) {
    std::string user, pass;
    std::getline(std::cin, user);
    std::getline(std::cin, pass);
    while (!user.empty() && (user.back() == '\r')) user.pop_back();
    while (!pass.empty() && (pass.back() == '\r')) pass.pop_back();
    rl_ach_init("gc", read_ram, nullptr);
    rl_ra_set_data_dir(data_dir.c_str());
    rl_ra_on_notice(on_notice, nullptr);
    if (!rl_ra_enable("RecompfulJoe", version.c_str())) { std::printf("ra-login: failed: not built in\n"); return 1; }
    rl_ra_login(user.c_str(), pass.c_str());
    int r = ra_cli_wait(1);
    rl_ra_shutdown();
    if (r == 1) { std::printf("ra-login: ok\n"); return 0; }
    std::printf("ra-login: failed: %s\n", last_failure.empty() ? "no answer from retroachievements.org" : last_failure.c_str());
    return 1;
}

int achieve_cli_logout(const std::string& data_dir) {
    rl_ach_init("gc", read_ram, nullptr);
    rl_ra_set_data_dir(data_dir.c_str());
    rl_ra_enable("RecompfulJoe", "0");
    rl_ra_logout();
    rl_ra_shutdown();
    std::printf("ra-logout: done\n");
    return 0;
}
