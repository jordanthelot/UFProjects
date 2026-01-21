#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include "Classes_and_thangs.h"
#include "Variables.h"

int main() {
  ifstream file("config.cfg");
  string line;
  getline(file, line);
  int columns = stoi(line);
  getline(file, line);
  int rows = stoi(line);
  file.close();
  GameboardCreation board;
  sf::RenderWindow Main_window(sf::VideoMode(columns * 32, (rows*32)+100), "Welcome window", sf::Style::Default);
  sf::Event title_event;
  ClassesAndThangs game;

  game.render_title_window.Create_title_image(Main_window);

  bool game_started = false;

  while (Main_window.isOpen()) {
    while (Main_window.pollEvent(title_event)) {
      if (title_event.type == sf::Event::Closed || (title_event.type == sf::Event::KeyPressed && title_event.key.code == sf::Keyboard::X)) {
        Main_window.close();
      } else if (title_event.type == sf::Event::KeyPressed && title_event.key.code == sf::Keyboard::Return && !game.render_title_window.user_input.empty()) {
        game_started = true;
        break;
      }
      else {
        game.render_title_window.handle_input(title_event);
      }
    }

    if (game_started) {
      Main_window.close();
      break;
    }

    game.render_title_window.Display(Main_window);
  }
sf::RenderWindow Game_window(sf::VideoMode(columns*32, (rows*32)+100), "Minesweeper", sf::Style::Default);

  sf::Event game_event;
  ClassesAndThangs game_start;
  sf::Event game_pause_event;

  game_start.game_window.Create_game_board(Game_window,board);
  game_start.game_window.loadnumber();


  sf::Texture flag_texture;
  flag_texture.loadFromFile("flag.png");
  std::vector<sf::Sprite> flag_sprites;
  sf::Texture tile_revealed_texture;
  tile_revealed_texture.loadFromFile("tile_revealed.png");
  std::vector<sf::Sprite> tile_revealed_sprites;
  sf::Texture tile_hidden;
  tile_hidden.loadFromFile("tile_hidden.png");
  std::vector<sf::Sprite> tile_hidden_sprites;





  board.remaining_mines = game_start.game_window.mine_count;
  while (Game_window.isOpen()) {
    sf::String name_ = game.render_title_window.user_typed_name.getString();
    std::string name = name_.toAnsiString();

    game_start.game_window.Display_game_board(Game_window,board);




    if (board.game_paused) {
      for (int col = 0; col < game_start.game_window.columns; ++col) {
        for (int row = 0; row < game_start.game_window.rows; ++row) {
          sf::Sprite pause_sprite;
          pause_sprite.setTexture(tile_revealed_texture);
          pause_sprite.setPosition(col * 32, row * 32);
          Game_window.draw(pause_sprite);
        }
      }
    } else {
      for (int col = 0; col < game_start.game_window.columns; ++col) {
        for (int row = 0; row < game_start.game_window.rows; ++row) {
          auto& tile = game_start.game_window.gameboard[col][row];
          sf::Sprite sprite;
          if (tile.flag) {
            sprite.setTexture(flag_texture);
          } else if (tile.revealed) {
            sprite.setTexture(tile_revealed_texture);
            if (!tile.mine && tile.adjacent_mines > 0) {
              sf::Sprite num_sprite = game_start.game_window.number_board_sprite[tile.adjacent_mines - 1];
              num_sprite.setPosition(col * 32, row * 32);
              Game_window.draw(num_sprite);
            }
          } else {
            sprite.setTexture(tile_hidden);
          }
          sprite.setPosition(col * 32, row * 32);
          Game_window.draw(sprite);

        }
      }
    }


    if (!board.game_paused) {
      game_start.game_window.drawNumbers(Game_window);
    }


    if (game_start.game_window.debug_mode && !board.game_paused) {
      for (const auto& [col, row] : board.mines) {
        game_start.game_window.mines_sprite.setPosition(col * 32.f, row * 32.f);
        Game_window.draw(game_start.game_window.mines_sprite);
      }
    }

    if (board.game_over) {
      for (const auto& [col, row] : board.mines) {
        game_start.game_window.mines_sprite.setPosition(col * 32.f, row * 32.f);
        Game_window.draw(game_start.game_window.mines_sprite);
      }
        game_start.game_window.current_smiley = "face_lose.png";
      board.remaining_mines = game_start.game_window.mine_count;
    }
    if (board.game_won) {
      for (int i = 0; i < game_start.game_window.columns; ++i) {
        for (int j = 0; j < game_start.game_window.rows; ++j) {
          if (game_start.game_window.gameboard[i][j].mine) {
            game_start.game_window.gameboard[i][j].flag = true;
          }
        }
      }
      game_start.game_window.current_smiley = "face_win.png";
      board.remaining_mines = game_start.game_window.mine_count;
    }



    //logic to see if mouse was clicked

    sf::Vector2i mousePixelPos = sf::Mouse::getPosition(Game_window);
    sf::Vector2f mouseWorldPos = Game_window.mapPixelToCoords(mousePixelPos);

    while (Game_window.pollEvent(game_event)) {
      board.leader_board_just_closed = false;
      //logic to see if leaderboard was clicked
      if (!board.timer_started){
        board.start = std::chrono::steady_clock::now();
        board.timer_started = true;
      }
      if (mouseWorldPos.x >= static_cast<float>(board.leaderboard_button_coordinates[0]) && mouseWorldPos.x <= static_cast<float>(board.leaderboard_button_coordinates[0]) + static_cast<float>(board.leaderboard_button_coordinates[2]) &&
    mouseWorldPos.y >= static_cast<float>(board.leaderboard_button_coordinates[1]) && mouseWorldPos.y <= static_cast<float>(board.leaderboard_button_coordinates[1]) + static_cast<float>(board.leaderboard_button_coordinates[3]) && game_event.type == sf::Event::MouseButtonPressed) {
        if (!board.game_paused) {
          auto now = std::chrono::steady_clock::now();
          board.elapsed_seconds_b4_pause += std::chrono::duration_cast<std::chrono::duration<double>>(now - board.start).count();
        }
        bool original_paused_state = board.game_paused;
        std::string original_tile_state = game_start.game_window.current_tile;
        board.game_paused = true;


        std::vector<sf::Sprite> pause_revealed_sprites;
        for (int i = 0; i < game_start.game_window.columns; i++) {
          for (int j = 0; j < game_start.game_window.rows; j++) {
            sf::Sprite tile_sprite;
            tile_sprite.setTexture(tile_revealed_texture);
            tile_sprite.setPosition(i * 32.f, j * 32.f);
            pause_revealed_sprites.push_back(tile_sprite);
          }
        }

        Game_window.clear();
        game_start.game_window.Display_game_board(Game_window,board);



        for (const auto& sprite : pause_revealed_sprites) {
          Game_window.draw(sprite);
        }


        Game_window.display();

        sf::RenderWindow Leaderboard_(sf::VideoMode(columns*16, (rows*16)+50), "Welcome", sf::Style::Default);
        sf::Event leader_event;
        ClassesAndThangs leaderboard;

        leaderboard.leaderboard.Create_leaderboard(Leaderboard_);

        while (Leaderboard_.isOpen()) {
          leaderboard.leaderboard.Display(Leaderboard_);
          while (Leaderboard_.pollEvent(leader_event)) {
            if (leader_event.type == sf::Event::Closed) {
              board.leader_board_just_closed = true;
              pause_revealed_sprites.clear();
              game_start.game_window.current_tile = original_tile_state;
              Game_window.clear();
              game_start.game_window.Display_game_board(Game_window,board);
              Leaderboard_.close();
              if (!board.game_over || !board.game_won) {
                board.game_paused = original_paused_state;
                if (!original_paused_state) {
                  board.start = std::chrono::steady_clock::now();
                }
              }else {
                board.game_paused = true;
              }
              Game_window.display();
            }
          }
        }
    }//end of leaderboard logic
      if (mouseWorldPos.x >= static_cast<float>(board.smiley_button_coordinates[0]) && mouseWorldPos.x <= static_cast<float>(board.smiley_button_coordinates[2]) + static_cast<float>(board.smiley_button_coordinates[0]) &&
       mouseWorldPos.y >= static_cast<float>(board.smiley_button_coordinates[1]) && mouseWorldPos.y <= static_cast<float>(board.smiley_button_coordinates[3]) + static_cast<float>(board.smiley_button_coordinates[1]) && game_event.type == sf::Event::MouseButtonPressed) {
        board.mines.clear();
        board.flag_placed = 0;

        board.remaining_mines = game_start.game_window.mine_count;
        board.start = std::chrono::high_resolution_clock::now();
        board.remaining_mines = game_start.game_window.mine_count;

        for (int col = 0; col < game_start.game_window.columns; ++col) {
          for (int row = 0; row < game_start.game_window.rows; ++row) {
            game_start.game_window.gameboard[col][row].revealed = false;
            game_start.game_window.gameboard[col][row].flag = false;
            game_start.game_window.gameboard[col][row].mine = false;
            game_start.game_window.gameboard[col][row].adjacent_mines = 0;
          }
        }

        setMines(game_start.game_window.mines_sprite, Game_window, board,
         game_start.game_window.columns, game_start.game_window.rows, game_start.game_window.mine_count);
        for (const auto& [col, row] : board.mines) {
          game_start.game_window.gameboard[col][row].mine = true;
        }


        game_start.game_window.checkadjacent();

        board.game_paused = false;
        game_start.game_window.current_pause = "pause.png";
        game_start.game_window.current_tile = "tile_hidden.png";
        board.elapsed_seconds_b4_pause = 0;
        game_start.game_window.debug_mode = false;
        board.timer_stopped_for_game_over = false;
        board.timer_stopped_for_game_won = false;
        board.game_over = false;
        board.game_won = false;
        board.leader_board_just_closed = false;

        if (game_start.game_window.current_smiley == "face_lose.png") {
          game_start.game_window.current_smiley ="face_happy.png";
          board.game_over = false;
        }
        if (game_start.game_window.current_smiley == "face_win.png") {
          game_start.game_window.current_smiley ="face_happy.png";
          board.game_won = false;
        }
       }
      if (mouseWorldPos.x >= static_cast<float>(board.pause_button_coordinates[0]) && mouseWorldPos.x <= static_cast<float>(board.pause_button_coordinates[2]) + static_cast<float>(board.pause_button_coordinates[0]) &&
      mouseWorldPos.y >= static_cast<float>(board.pause_button_coordinates[1]) && mouseWorldPos.y <= static_cast<float>(board.pause_button_coordinates[3]) + static_cast<float>(board.pause_button_coordinates[1]) && game_event.type == sf::Event::MouseButtonPressed && !board.game_over &&!board.game_won) {
        board.game_paused = !board.game_paused;
        if (board.game_paused) {
          auto now_ = std::chrono::steady_clock::now();
          board.elapsed_seconds_b4_pause += std::chrono::duration_cast<std::chrono::seconds>(now_ - board.start).count();
          game_start.game_window.current_tile = "tile_revealed.png";
          game_start.game_window.current_pause = "play.png";
          sf::Sprite sprite;
        }else {
          board.start = std::chrono::steady_clock::now();
          game_start.game_window.current_tile = "tile_hidden.png";
          game_start.game_window.current_pause = "pause.png";
        }
      }
      //game_unpaused logic
      if (!board.game_paused && !board.game_over and !board.game_won) {
        if (!board.leader_board_just_closed) {
          if (mouseWorldPos.x >= static_cast<float>(board.debug_button_coordinates[0]) && mouseWorldPos.x <= static_cast<float>(board.debug_button_coordinates[2]) + static_cast<float>(board.debug_button_coordinates[0]) &&
        mouseWorldPos.y >= static_cast<float>(board.debug_button_coordinates[1]) && mouseWorldPos.y <= static_cast<float>(board.debug_button_coordinates[3]) + static_cast<float>(board.debug_button_coordinates[1]) && game_event.type == sf::Event::MouseButtonPressed) {
            game_start.game_window.debug_mode = !game_start.game_window.debug_mode;
        }
          if (!board.game_paused && !board.game_over and !board.game_won) {
        // Right-click to place flags
        if (game_event.type == sf::Event::MouseButtonPressed && game_event.mouseButton.button == sf::Mouse::Right) {
          sf::Vector2i mousePixels = sf::Mouse::getPosition(Game_window);
          sf::Vector2f mouseWorld = Game_window.mapPixelToCoords(mousePixels);
          int tileX = static_cast<int>(mouseWorld.x) / 32;
          int tileY = static_cast<int>(mouseWorld.y) / 32;

          if (tileY <= game_start.game_window.rows - 1) {
            float tileCenterX = tileX * 32 + 32 / 2.f;
            float tileCenterY = tileY * 32 + 32 / 2.f;

            if (tileX >= 0 && tileX < game_start.game_window.columns &&
            tileY >= 0 && tileY < game_start.game_window.rows) {
              auto& tile = game_start.game_window.gameboard[tileX][tileY];
              if (!tile.revealed) {
                tile.flag = !tile.flag;// toggle flag
                if (tile.flag) {
                  board.flag_placed++;
                } else {
                  board.flag_placed--;
                }
                board.remaining_mines = game_start.game_window.mine_count - board.flag_placed;
              }
    }
          }
        }


        if (game_event.type == sf::Event::MouseButtonPressed && game_event.mouseButton.button == sf::Mouse::Left) {
          sf::Vector2i mousePixels = sf::Mouse::getPosition(Game_window);
          sf::Vector2f mouseWorld = Game_window.mapPixelToCoords(mousePixels);
          int tileX = static_cast<int>(mouseWorld.x) / 32;
          int tileY = static_cast<int>(mouseWorld.y) / 32;

          auto& tile = game_start.game_window.gameboard[tileX][tileY];
          if (tileY <= game_start.game_window.rows - 1 && !tile.flag) {
            float tileCenterX = tileX * 32 + 32 / 2.f;
            float tileCenterY = tileY * 32 + 32 / 2.f;

            sf::Sprite tile_revealed;
            tile_revealed.setTexture(tile_revealed_texture);
            tile_revealed.setOrigin(tile_revealed.getLocalBounds().width / 2, tile_revealed.getLocalBounds().height / 2);
            tile_revealed.setPosition(tileCenterX, tileCenterY);
            tile_revealed_sprites.push_back(tile_revealed);

            if (game_start.game_window.gameboard[tileX][tileY].flag) {
              game_start.game_window.removeFlag(tileX, tileY,board);
              // Don't forget to update the flag_sprites vector
              for (auto it = flag_sprites.begin(); it != flag_sprites.end();) {
                sf::Vector2f flag_spritePosition = it->getPosition();
                int tileX_ = static_cast<int>(flag_spritePosition.x - 16) / 32; // Adjust for sprite origin
                int tileY_ = static_cast<int>(flag_spritePosition.y - 16) / 32; // Adjust for sprite origin
                if (tileX == tileX_ && tileY == tileY_) {
                  it = flag_sprites.erase(it);
                } else {
                  ++it;
                }
              }
            }

            if (!game_start.game_window.gameboard[tileX][tileY].mine) {
              game_start.game_window.Reveal(tileX, tileY);
            }


            for (int i = 0; i < board.mines.size(); i++) {
              int first = board.mines[i].first;
              int second = board.mines[i].second;
              if (first == tileX && second == tileY) {
                board.game_over = true;
                board.game_over_time = std::chrono::steady_clock::now();
                auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(board.game_over_time - board.start);
                board.final_time = board.elapsed_seconds_b4_pause + static_cast<int>(elapsed.count());
              }
            }
            if (game_start.game_window.win(game_start.game_window.gameboard, game_start.game_window.columns, game_start.game_window.rows)) {
              board.game_won = true;
              board.game_won_time = std::chrono::steady_clock::now();
              auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(board.game_won_time - board.start);
              board.final_time_2 = board.elapsed_seconds_b4_pause + static_cast<int>(elapsed.count());
              board.timer_stopped_for_game_won = true;
            }
          }
        }
      }
    }
        }

      }

      Game_window.display();
    }

    return 0;
  }
