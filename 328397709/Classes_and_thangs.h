#ifndef CLASSES_AND_THANGS_H
#define CLASSES_AND_THANGS_H

#include <iostream>
#include <SFML/Graphics.hpp>
#include <SFML/Window.hpp>
#include <fstream>
using namespace std;
#include <vector>
#include <random>
#include "Variables.h"
//using the same values from the cpp file here

struct Numbers{
    bool mine = false;
    bool revealed = false;
    bool flag = false;
    int adjacent_mines = 0;
};

void setMines(sf::Sprite &sprite,sf::RenderWindow &window,GameboardCreation& board, int col_count,int row_count,int mine_count) {
    static std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_int_distribution<> dist(0, row_count-1);
    std::uniform_int_distribution<> dist2(0, col_count-1);


    while (board.mines.size() < mine_count) {
        int random_fal2 = dist2(gen);
        int random_fal = dist(gen);
        board.mines.push_back(std::make_pair(random_fal2, random_fal));
    }

    for (const auto& [col, row] : board.mines) {
        sprite.setPosition(col * 32.f, row * 32.f);
        window.draw(sprite);
    }
}


void setText(sf::Text &text, float x, float y) {
    sf::FloatRect textRect = text.getLocalBounds();
    text.setOrigin(textRect.left + textRect.width / 2.0f,
                   textRect.top + textRect.height / 2.0f);
    text.setPosition(sf::Vector2f(x, y));
}

void set_Tile(sf::Sprite &sprite,sf::RenderWindow &window, int col_count,int row_count) {
    for (int i = 0; i < col_count; i++) {
        for (int j = 0; j < row_count; j++) {
            sprite.setPosition(sf::Vector2f(i * 32, j * 32));
            window.draw(sprite);
        }
    }
}


void draw_digits(sf::Sprite &sprite, vector <int> digits,int rows,sf::RenderWindow &window,int starting_x){
    for (int i = 0; i < digits.size(); i++) {
        if (digits[i] == 0) {
            sprite.setTextureRect(sf::IntRect(0,0,21,32));
            sprite.setPosition(starting_x,16 + (rows + 0.5)*32);
            starting_x += 21;
            window.draw(sprite);
        }
        if (digits[i] == 1) {
            sprite.setTextureRect(sf::IntRect(21,0,21,32));
            sprite.setPosition(starting_x,16 + (rows + 0.5)*32);
            starting_x += 21;
            window.draw(sprite);
        }
        if (digits[i] == 2) {
            sprite.setTextureRect(sf::IntRect(42,0,21,32));
            sprite.setPosition(starting_x,16 + (rows + 0.5)*32);
            starting_x += 21;
            window.draw(sprite);
        }
        if (digits[i] == 3) {
            sprite.setTextureRect(sf::IntRect(3*21,0,21,32));
            sprite.setPosition(starting_x,16 + (rows + 0.5)*32);
            starting_x += 21;
            window.draw(sprite);
        }
        if (digits[i] == 4) {
            sprite.setTextureRect(sf::IntRect(4*21,0,21,32));
            sprite.setPosition(starting_x,16 + (rows + 0.5)*32);
            starting_x += 21;
            window.draw(sprite);
        }
        if (digits[i] == 5) {
            sprite.setTextureRect(sf::IntRect(5*21,0,21,32));
            sprite.setPosition(starting_x,16 + (rows + 0.5)*32);
            starting_x += 21;
            window.draw(sprite);
        }
        if (digits[i] == 6) {
            sprite.setTextureRect(sf::IntRect(6*21,0,21,32));
            sprite.setPosition(starting_x,16 + (rows + 0.5)*32);
            starting_x += 21;
            window.draw(sprite);
        }
        if (digits[i] == 7) {
            sprite.setTextureRect(sf::IntRect(7*21,0,21,32));
            sprite.setPosition(starting_x,16 + (rows + 0.5)*32);
            starting_x += 21;
            window.draw(sprite);
        }
        if (digits[i] == 8) {
            sprite.setTextureRect(sf::IntRect(8*21,0,21,32));
            sprite.setPosition(starting_x,16 + (rows + 0.5)*32);
            starting_x += 21;
            window.draw(sprite);
        }
        if (digits[i] == 9) {
            sprite.setTextureRect(sf::IntRect(9*21,0,21,32));
            sprite.setPosition(starting_x,16 + (rows + 0.5)*32);
            starting_x += 21;
            window.draw(sprite);
        }
    }

}
//implementing the timer
class ClassesAndThangs {
public:
    class Render_Title_Window {
    public:
        sf::Texture title_texture;
        sf::Image title_image;
        sf::Sprite title_sprite;
        sf::Text title_text;
        sf::Text enter_name;
        sf::Text user_typed_name;
        sf::Text cursor_font;
        sf::Font standard_font;
        std::string user_input = "";
        int columns,rows;



        void Create_title_image(sf::RenderWindow &window) {
            // Read configuration
            ifstream file("config.cfg");
            string line;
            getline(file, line);
            columns = stoi(line);
            getline(file, line);
            rows = stoi(line);
            file.close();
            title_image.create(columns * 32, (rows *32)+100, sf::Color::Blue);
            title_texture.loadFromImage(title_image);
            title_sprite.setTexture(title_texture);
            standard_font.loadFromFile("font.ttf");
            Set_text();
        }

        void Set_text() {
            title_text.setFont(standard_font);
            enter_name.setFont(standard_font);
            user_typed_name.setFont(standard_font);
            cursor_font.setFont(standard_font);

            title_text.setString("WELCOME TO MINESWEEPER!");
            enter_name.setString("Enter your name");
            cursor_font.setString("|");

            title_text.setCharacterSize(24);
            enter_name.setCharacterSize(20);
            user_typed_name.setCharacterSize(18);
            cursor_font.setCharacterSize(18);

            title_text.setColor(sf::Color::White);
            enter_name.setColor(sf::Color::White);
            user_typed_name.setColor(sf::Color::Yellow);
            cursor_font.setColor(sf::Color::Yellow);

            title_text.setStyle(sf::Text::Bold | sf::Text::Underlined);
            enter_name.setStyle(sf::Text::Bold);
            user_typed_name.setStyle(sf::Text::Bold);

            setText(title_text, (columns * 32)/2, ((rows*32)/2)-150);
            setText(enter_name, ((columns * 32)/2), ((rows*32)/2)-75);
            setText(user_typed_name, ((columns * 32)/2)-50, ((rows*32)/2)-45);
            setText(cursor_font, ((columns * 32)/2)-50, ((rows*32)/2)-45);
        }

        void handle_input(sf::Event& event) {
            if (event.type == sf::Event::TextEntered) {
                if (event.text.unicode < 128) {
                    if (event.text.unicode == '\b') {
                        if (!user_input.empty()) {
                            user_input.pop_back();
                        }
                    } else if (event.text.unicode == '\r') {
                        // Enter key pressed
                    } else {
                        if (user_input.size() < 10) {
                            if (isalpha(event.text.unicode)) {
                                if (user_input.empty()) {
                                    user_input += static_cast<char>(toupper(event.text.unicode));
                                } else {
                                    user_input += static_cast<char>(tolower(event.text.unicode));
                                }
                            }
                        }
                    }
                }
            }
        }

        void Display(sf::RenderWindow& window) {
            window.clear();
            window.draw(title_sprite);
            window.draw(title_text);
            window.draw(enter_name);

            user_typed_name.setString(user_input);

            sf::FloatRect textRect = user_typed_name.getLocalBounds();
            cursor_font.setPosition((columns * 32)/2 + textRect.width, ((rows*32)/2)-35);

            window.draw(user_typed_name);
            window.draw(cursor_font);
            window.display();
        }
    };

    class Leaderboard {
        public:
        sf::Texture leaderboard_texture;
        sf::Image leaderboard_image;
        sf::Sprite leaderboard_sprite;
        sf::Text leaderboard_text;
        sf::Text person_1_text;
        sf::Text person_2_text;
        sf::Text person_3_text;
        sf::Text person_4_text;
        sf::Text person_5_text;
        sf::Text number_1_text;
        sf::Text number_2_text;
        sf::Text number_3_text;
        sf::Text number_4_text;
        sf::Text number_5_text;
        sf::Text time_1_text;
        sf::Text time_2_text;
        sf::Text time_3_text;
        sf::Text time_4_text;
        sf::Text time_5_text;
        sf::Font standard_font;
        bool leader_board_on = false;

        void Create_leaderboard(sf::RenderWindow &window) {
            ifstream file("config.cfg");
            string line;
            getline(file, line);
            int columns = stoi(line);
            getline(file, line);
            int rows = stoi(line);
            file.close();
            leaderboard_image.create(columns * 16, (rows*16)+50, sf::Color::Blue);
            leaderboard_texture.loadFromImage(leaderboard_image);
            leaderboard_sprite.setTexture(leaderboard_texture);
            standard_font.loadFromFile("font.ttf");
            Set_text(columns * 16,(rows * 16) + 50);
        }

        void Set_text(int width, int height) {
    // Title
    leaderboard_text.setFont(standard_font);
    leaderboard_text.setCharacterSize(24);
    leaderboard_text.setFillColor(sf::Color::White);
    leaderboard_text.setStyle(sf::Text::Bold | sf::Text::Underlined);
    leaderboard_text.setString("LEADERBOARD");
    setText(leaderboard_text, 0.5 * width, 0.12 * height);

    // Array of Y positions for rows
    double y_starts[5] = {0.30, 0.40, 0.50, 0.60, 0.70};

    // Ranks (numbers)
    number_1_text.setFont(standard_font); number_1_text.setCharacterSize(18); number_1_text.setFillColor(sf::Color::White); number_1_text.setStyle(sf::Text::Bold); number_1_text.setString("1");
    setText(number_1_text, 0.20 * width, y_starts[0] * height);
    number_2_text.setFont(standard_font); number_2_text.setCharacterSize(18); number_2_text.setFillColor(sf::Color::White); number_2_text.setStyle(sf::Text::Bold); number_2_text.setString("2");
    setText(number_2_text, 0.20 * width, y_starts[1] * height);
    number_3_text.setFont(standard_font); number_3_text.setCharacterSize(18); number_3_text.setFillColor(sf::Color::White); number_3_text.setStyle(sf::Text::Bold); number_3_text.setString("3");
    setText(number_3_text, 0.20 * width, y_starts[2] * height);
    number_4_text.setFont(standard_font); number_4_text.setCharacterSize(18); number_4_text.setFillColor(sf::Color::White); number_4_text.setStyle(sf::Text::Bold); number_4_text.setString("4");
    setText(number_4_text, 0.20 * width, y_starts[3] * height);
    number_5_text.setFont(standard_font); number_5_text.setCharacterSize(18); number_5_text.setFillColor(sf::Color::White); number_5_text.setStyle(sf::Text::Bold); number_5_text.setString("5");
    setText(number_5_text, 0.20 * width, y_starts[4] * height);

    // Names
    person_1_text.setFont(standard_font); person_1_text.setCharacterSize(18); person_1_text.setFillColor(sf::Color::White); person_1_text.setStyle(sf::Text::Bold); person_1_text.setString("Alex");
    setText(person_1_text, 0.50 * width, y_starts[0] * height);
    person_2_text.setFont(standard_font); person_2_text.setCharacterSize(18); person_2_text.setFillColor(sf::Color::White); person_2_text.setStyle(sf::Text::Bold); person_2_text.setString("Bruce");
    setText(person_2_text, 0.50 * width, y_starts[1] * height);
    person_3_text.setFont(standard_font); person_3_text.setCharacterSize(18); person_3_text.setFillColor(sf::Color::White); person_3_text.setStyle(sf::Text::Bold); person_3_text.setString("Carl");
    setText(person_3_text, 0.50 * width, y_starts[2] * height);
    person_4_text.setFont(standard_font); person_4_text.setCharacterSize(18); person_4_text.setFillColor(sf::Color::White); person_4_text.setStyle(sf::Text::Bold); person_4_text.setString("Dan");
    setText(person_4_text, 0.50 * width, y_starts[3] * height);
    person_5_text.setFont(standard_font); person_5_text.setCharacterSize(18); person_5_text.setFillColor(sf::Color::White); person_5_text.setStyle(sf::Text::Bold); person_5_text.setString("Eve");
    setText(person_5_text, 0.50 * width, y_starts[4] * height);

    // Times
    time_1_text.setFont(standard_font); time_1_text.setCharacterSize(18); time_1_text.setFillColor(sf::Color::White); time_1_text.setStyle(sf::Text::Bold); time_1_text.setString("07:01");
    setText(time_1_text, 0.80 * width, y_starts[0] * height);
    time_2_text.setFont(standard_font); time_2_text.setCharacterSize(18); time_2_text.setFillColor(sf::Color::White); time_2_text.setStyle(sf::Text::Bold); time_2_text.setString("09:04");
    setText(time_2_text, 0.80 * width, y_starts[1] * height);
    time_3_text.setFont(standard_font); time_3_text.setCharacterSize(18); time_3_text.setFillColor(sf::Color::White); time_3_text.setStyle(sf::Text::Bold); time_3_text.setString("10:03");
    setText(time_3_text, 0.80 * width, y_starts[2] * height);
    time_4_text.setFont(standard_font); time_4_text.setCharacterSize(18); time_4_text.setFillColor(sf::Color::White); time_4_text.setStyle(sf::Text::Bold); time_4_text.setString("11:24");
    setText(time_4_text, 0.80 * width, y_starts[3] * height);
    time_5_text.setFont(standard_font); time_5_text.setCharacterSize(18); time_5_text.setFillColor(sf::Color::White); time_5_text.setStyle(sf::Text::Bold); time_5_text.setString("12:15");
    setText(time_5_text, 0.80 * width, y_starts[4] * height);
}



        void Display(sf::RenderWindow &window) {
            window.clear();
            window.draw(leaderboard_sprite);
            window.draw(leaderboard_text);
            window.draw(person_1_text);
            window.draw(person_2_text);
            window.draw(person_3_text);
            window.draw(person_4_text);
            window.draw(person_5_text);
            window.draw(number_1_text);
            window.draw(number_2_text);
            window.draw(number_3_text);
            window.draw(number_4_text);
            window.draw(number_5_text);
            window.draw(time_1_text);
            window.draw(time_2_text);
            window.draw(time_3_text);
            window.draw(time_4_text);
            window.draw(time_5_text);
            window.display();
        }

    };
    class Render_game_window {
    public:
        sf::Texture game_board_texture;
        sf::Image game_board_image;
        sf::Image board_tile;
        sf::Texture board_tile_texture;
        sf:: Sprite board_tile_sprite;
        sf::Sprite game_board_sprite;
        float columns, rows, mine_count;
        sf::Image smiley;
        sf::Texture smiley_texture;
        sf::Sprite smiley_sprite;
        sf::Image debug;
        sf::Texture debug_texture;
        sf::Sprite debug_sprite;
        sf::Image leaderboard_button;
        sf::Texture leaderboard_button_texture;
        sf::Sprite leaderboard_button_sprite;
        sf::Image pause_button;
        sf::Texture pause_button_texture;
        sf::Sprite pause_button_sprite;
        sf::Image digits;
        sf::Texture digits_texture;
        sf::Sprite digits_sprite;
        sf::Image create_mines;
        sf::Texture mines_texture;
        sf::Sprite mines_sprite;
        sf::Image flag_image;
        sf::Texture flag_texture;
        sf::Sprite flag_sprite;
        int count = 0;
        sf::Image unpause;
        sf::Texture unpause_texture;
        string current_tile = "tile_hidden.png";
        string current_pause = "pause.png";
        string current_smiley = "face_happy.png";
        int before_pause = 0;
        vector<int> timer_vector;
        bool debug_mode = false;
        bool game_paused = false;
        std::vector <sf::Texture> number_board;
        std::vector <sf::Sprite> number_board_sprite;
        std::vector<std::vector<Numbers>> gameboard;



    void Create_game_board(sf::RenderWindow &window, GameboardCreation& board) {
        // Read configuration
        ifstream file("config.cfg");
        string line;
        getline(file, line);
        columns = stoi(line);
        getline(file, line);
        rows = stoi(line);
        getline(file, line);
        mine_count = stoi(line);
        file.close();
    // Create game board background
    game_board_image.create(columns * 32, (rows * 32)+100, sf::Color::White);
    game_board_texture.loadFromImage(game_board_image);
    game_board_sprite.setTexture(game_board_texture);



    // Load tile textures
    board_tile.loadFromFile(current_tile);
    board_tile_texture.loadFromImage(board_tile);
    board_tile_sprite.setTexture(board_tile_texture);

    // Load mine texture
    create_mines.loadFromFile("mine.png");
    mines_texture.loadFromImage(create_mines);
    mines_sprite.setTexture(mines_texture);

        flag_image.loadFromFile("flag.png");
        flag_texture.loadFromImage(flag_image);
        flag_sprite.setTexture(flag_texture);

    // Initialize gameboard vector
    gameboard.clear();
    gameboard.resize(columns);
    for (int i = 0; i < columns; i++) {
        gameboard[i].resize(rows);
        for (int j = 0; j < rows; j++) {
            gameboard[i][j].mine = false;
            gameboard[i][j].revealed = false;
            gameboard[i][j].flag = false;
            gameboard[i][j].adjacent_mines = 0;
        }
    }

        board.flag_placed = 0;

    setMines(mines_sprite, window, board, columns, rows, mine_count);
    set_Tile(board_tile_sprite, window, columns, rows);

    // Mark mine positions in gameboard
    for (const auto& [col, row] : board.mines) {
        if (col < columns && row < rows) {
            gameboard[col][row].mine = true;
        }
    }


    checkadjacent();
}



        void Display_game_board(sf::RenderWindow &window, GameboardCreation& board) {
        // Draw game window
        window.draw(game_board_sprite);


        if ("current_tile.png" != current_tile) {
            board_tile.loadFromFile(current_tile);
            board_tile_texture.loadFromImage(board_tile);
            board_tile_sprite.setTexture(board_tile_texture);
        }

        set_Tile(board_tile_sprite, window, columns, rows);

            //logic for implementing the buttons and such
            //smiley
            smiley.loadFromFile(current_smiley);
            smiley_texture.loadFromImage(smiley);
            smiley_sprite.setTexture(smiley_texture);
            smiley_sprite.setPosition((columns/2)*32,(rows + 0.5)*32);
            board.smiley_button_coordinates.push_back(static_cast<int>(smiley_sprite.getPosition().x));
            board.smiley_button_coordinates.push_back(static_cast<int>(smiley_sprite.getPosition().y));
            board.smiley_button_coordinates.push_back(static_cast<int>(smiley_sprite.getLocalBounds().width));
            board.smiley_button_coordinates.push_back(static_cast<int>(smiley_sprite.getLocalBounds().height));
            window.draw(smiley_sprite);

            //Debug button
            debug.loadFromFile("debug.png");
            debug_texture.loadFromImage(debug);
            debug_sprite.setTexture(debug_texture);
            debug_sprite.setPosition((columns * 32)-304,(rows + 0.5)*32);
            board.debug_button_coordinates.push_back(static_cast<int>(debug_sprite.getPosition().x));
            board.debug_button_coordinates.push_back(static_cast<int>(debug_sprite.getPosition().y));
            board.debug_button_coordinates.push_back(static_cast<int>(debug_sprite.getLocalBounds().width));
            board.debug_button_coordinates.push_back(static_cast<int>(debug_sprite.getLocalBounds().height));
            window.draw(debug_sprite);

            //leaderboard button
            leaderboard_button.loadFromFile("leaderboard.png");
            leaderboard_button_texture.loadFromImage(leaderboard_button);
            leaderboard_button_sprite.setTexture(leaderboard_button_texture);
            leaderboard_button_sprite.setPosition((columns * 32) - 176,(rows + 0.5)*32);
            board.leaderboard_button_coordinates.push_back(static_cast<int>(leaderboard_button_sprite.getPosition().x));
            board.leaderboard_button_coordinates.push_back(static_cast<int>(leaderboard_button_sprite.getPosition().y));
            board.leaderboard_button_coordinates.push_back(static_cast<int>(leaderboard_button_sprite.getLocalBounds().width));
            board.leaderboard_button_coordinates.push_back(static_cast<int>(leaderboard_button_sprite.getLocalBounds().height));
            window.draw(leaderboard_button_sprite);

            //pause button
            pause_button.loadFromFile(current_pause);
            pause_button_texture.loadFromImage(pause_button);
            pause_button_sprite.setTexture(pause_button_texture);
            pause_button_sprite.setPosition((columns * 32) - 240,(rows + 0.5)*32);
            board.pause_button_coordinates.push_back(static_cast<int>(pause_button_sprite.getPosition().x));
            board.pause_button_coordinates.push_back(static_cast<int>(pause_button_sprite.getPosition().y));
            board.pause_button_coordinates.push_back(static_cast<int>(pause_button_sprite.getLocalBounds().width));
            board.pause_button_coordinates.push_back(static_cast<int>(pause_button_sprite.getLocalBounds().height));
            window.draw(pause_button_sprite);


            //drawing count
            digits.loadFromFile("digits.png");
            digits_texture.loadFromImage(digits);
            digits_sprite.setTexture(digits_texture);
        vector<int> counter_vector = {0, 0, 0};
            int num = 33;
        int display_mines = board.remaining_mines;
        bool is_negative = false;
        if (display_mines < 0) {
            is_negative = true;
            display_mines = abs(display_mines);
        }

        if (display_mines < 10) {
            counter_vector[0] = is_negative ? 10 : 0;
            counter_vector[1] = 0;
            counter_vector[2] = display_mines;
            draw_digits(digits_sprite, counter_vector, rows, window, num);
        } else if (display_mines >= 10 && display_mines <= 99) {
            // For double digits
            counter_vector[0] = is_negative ? 10 : 0;
            counter_vector[1] = display_mines / 10;
            counter_vector[2] = display_mines % 10;
            draw_digits(digits_sprite, counter_vector, rows, window, num);
        } else if (display_mines >= 100) {
            // For triple digits
            counter_vector[0] = display_mines / 100;
            counter_vector[1] = (display_mines / 10) % 10;
            counter_vector[2] = display_mines % 10;
            draw_digits(digits_sprite, counter_vector, rows, window, num);
        }

            //drawing the timer
            timer_vector = {0,0,0,0};
            vector<int> pause_vector = {0,0,0,0};
            int num_2 = (columns * 32) - 97;




            //implementing the timer as a lambda funciton
            auto timer = [&]() {
                int minutes = 0;
                int seconds = 0;
                int elapsed_seconds = 0;

                if (board.game_over) {
                    elapsed_seconds = board.final_time;
                }
                else if (board.game_won) {
                    elapsed_seconds = board.final_time_2;
                }
                else if (board.game_paused) {
                    elapsed_seconds = board.elapsed_seconds_b4_pause;
                }
                else {
                    auto now = std::chrono::steady_clock::now();
                    auto elapsed = std::chrono::duration_cast<std::chrono::seconds>(now - board.start);
                    elapsed_seconds = board.elapsed_seconds_b4_pause + static_cast<int>(elapsed.count());
                }

                minutes = elapsed_seconds / 60;
                seconds = elapsed_seconds % 60;

                timer_vector[0] = minutes / 10;
                timer_vector[1] = minutes % 10;
                timer_vector[2] = seconds / 10;
                timer_vector[3] = seconds % 10;

                draw_digits(digits_sprite, timer_vector, rows, window, num_2);
            };

            timer();
        }

        void checkadjacent() {
            for (int i = 0; i < columns; i++) {
                for (int j = 0; j < rows; j++) {
                    if (gameboard[i][j].mine) {
                        continue;
                    }
                    int count = 0;

                    //interesting. representing all 8 directions. (0,0),(0,1)(0,-1), etcl

                    for (int dx = -1; dx <= 1; dx++) {
                        for (int dy = -1; dy <= 1; dy++) {
                            //so (0,0) represents the current tile
                            if (dx == 0 && dy == 0) {
                                continue;
                            }
                            int nx = i + dx;
                            int ny = j + dy;
                            if (nx >= 0 && nx < columns && ny >= 0 && ny < rows) {
                                if (gameboard[nx][ny].mine) {
                                    count++;
                                }
                            }
                        }
                    }
                    gameboard[i][j].adjacent_mines = count;
                }
            }
        }

        void loadnumber() {
            // Clear existing textures if any
            number_board.clear();
            number_board_sprite.clear();

            // Reserve space for 8 number textures
            number_board.reserve(8);
            number_board_sprite.reserve(8);

            for (int i = 1; i <= 8; i++) {
                // Add a new texture to the vector
                number_board.emplace_back();
                // Load the texture
                if (!number_board.back().loadFromFile("number_" + std::to_string(i) + ".png")) {
                    std::cerr << "Failed to load number_" << i << ".png" << std::endl;
                }

                // Create sprite using the texture and add to sprite vector
                number_board_sprite.emplace_back(number_board.back());
            }
        }



        void Reveal(int col, int row) {

            if (col < 0 || row < 0 || col >= columns || row >= rows) {
                return;
            }
            if (gameboard[col][row].revealed || gameboard[col][row].flag) {
                return;
            }

            gameboard[col][row].revealed = true;
            if (gameboard[col][row].adjacent_mines == 0) {
                for (int i = -1; i <= 1; i++) {
                    for (int j = -1; j <= 1; j++) {
                        if (i == 0 && j == 0) {
                            continue;
                        }
                        Reveal(col + i,row + j);
                    }
                }
            }

        }


        void drawNumbers(sf::RenderWindow& window) {
            const int tileSize = 32;

            for (int i = 0; i < columns; i++) {
                for (int j = 0; j < rows; j++) {
                    // Only draw numbers for revealed tiles with adjacent mines
                    if (gameboard[i][j].revealed && !gameboard[i][j].mine &&
                        gameboard[i][j].adjacent_mines > 0 &&
                        gameboard[i][j].adjacent_mines <= number_board_sprite.size()) {

                        // Set position based on tile coordinates
                        number_board_sprite[gameboard[i][j].adjacent_mines - 1].setPosition(
                            static_cast<float>(i * tileSize),
                            static_cast<float>(j * tileSize)
                        );

                        // Draw the sprite
                        window.draw(number_board_sprite[gameboard[i][j].adjacent_mines - 1]);
                        }
                }
            }
        }

        // For removing flags as requested
        void removeFlag(int col, int row,GameboardCreation& bord) {
            if (col >= 0 && col < columns && row >= 0 && row < rows) {
                if (gameboard[col][row].flag) {
                    gameboard[col][row].flag = false;
                    // If you're tracking flag count, update it here
                    bord.flag_placed--;
                    bord.remaining_mines = mine_count - bord.flag_placed;
                }
            }
        }


        bool win(std::vector<std::vector<Numbers>> &board, int col, int row) {
        for (int i = 0; i < columns; i++) {
            for (int j = 0; j < rows; j++) {
                const auto& tile = gameboard[i][j];
                if (!tile.mine && !tile.revealed) {
                    return false;
                }
            }
        }
        return true;
    }






    };


    Render_Title_Window render_title_window;
    Leaderboard leaderboard;
    Render_game_window game_window;
};

#endif // CLASSES_AND_THANGS_H