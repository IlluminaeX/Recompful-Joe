// wiikit runtime — RetroAchievements (casual) through the rl-achievements library, which reads the
// game's own memory with RetroAchievements' GameCube addresses (RAM offset 0 = guest 0x80000000).
#pragma once
#include <string>
#include <vector>

extern std::string g_app_version;              // set by the game layer before wiiboot_main (for the User-Agent)

struct AchToast { std::string title, text; unsigned points = 0; double until = 0; bool kind_unlock = false; };

// Recomp Achievements (RecompLauncher's own system): call once after guest memory exists. Harmless when
// the game was not started by RecompLauncher.
void achieve_init(const std::string& data_dir, const std::string& hash_file, const std::string& version);
void achieve_event(const char* name);        // a named event RecompLauncher's list can map to an achievement
void achieve_save_loaded();
void achieve_disc_file(const std::string& path);   // the first read of a disc file (movies and stage data become events)

// RetroAchievements (casual). data_dir keeps the sign-in token; hash_file names a text file with the
// disc's RetroAchievements hash (data/ra.hash).
void achieve_ra_enable();                   // can be called any time after achieve_init
void achieve_login(const std::string& user, const std::string& password);
void achieve_frame();                       // once per presented frame
void achieve_stop();
bool achieve_running();
int achieve_status();                       // the RL_RA_ status, 0 when off
std::string achieve_user();
std::string achieve_game();
std::vector<AchToast>& achieve_toasts();    // popups to draw (the overlay removes the expired ones)
void achieve_signout();
std::string achieve_message();              // the newest sign-in message (for the menu)

// Tools run by the exe's own command line (vj/app.cpp): print their result and return an exit code.
int achieve_cli_hash(const std::string& disc_path, const std::string& out_file);
int achieve_cli_login(const std::string& data_dir, const std::string& version);   // user and password: two lines on stdin
int achieve_cli_logout(const std::string& data_dir);
