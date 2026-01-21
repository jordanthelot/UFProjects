
#ifndef GAMEBOARDCREATION_H
#define GAMEBOARDCREATION_H
#include "Classes_and_thangs.h"
using namespace std;
#include <fstream>
#include <vector>
#include <random>


class GameboardCreation {
  public:
  std::vector<int> smiley_button_coordinates;
  std::vector<int> leaderboard_button_coordinates;
  std::vector<int> debug_button_coordinates;
  std::vector<int> pause_button_coordinates;
  std::vector<int> unpause_button_coordinates;
  std::chrono::steady_clock::time_point start;
  std::chrono::steady_clock::time_point game_over_time;
  std::chrono::steady_clock::time_point game_won_time;
  bool timer_started = false;
  std::vector<std::pair<int, int>> mines;
  int elapsed_seconds_b4_pause = 0;
  bool game_paused = false;
  bool game_over = false;
  bool timer_stopped_for_game_over = false;
  bool timer_stopped_for_game_won = false;
  bool leader_board_just_closed = false;
  int final_time = 0;
  int final_time_2 = 0;
  bool game_won = false;
  int flag_placed = 0;
  int count;
  int remaining_mines = 0;
  bool game_happened = false;
};





#endif //GAMEBOARDCREATION_H
