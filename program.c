#include <stdio.h>
#include <ncurses.h>
#include <locale.h>
#include <time.h>
#include <stdlib.h>

#define MC COLOR_BLACK
#define MC2 COLOR_MAGENTA

int main() {
    setlocale(LC_ALL, "");
    initscr();
    if (has_colors) {
        start_color();
        init_pair(1, COLOR_BLACK, MC);
        init_pair(2, COLOR_RED, MC); //F and -
        init_pair(3, COLOR_BLUE, MC); //@
        init_pair(4, COLOR_GREEN, MC); //+
        init_pair(5, COLOR_CYAN, MC); //!
        init_pair(6, MC2, MC);
    }
   
    bkgd(COLOR_PAIR(1));

    noecho();
    curs_set(0);
    keypad(stdscr, TRUE);
    int cup_y = LINES - 18;
    int cup_x = COLS / 2 - 10 ;
      
    const char *banner[10] = {
    "               #   # ### #   ### ### ## ## ###                                ",
    "   ** **       # # # ##  #   #   # # # # # ##        * *      ^         * *          ",
    "  *  *  *      ## ## ### ### ### ### #   # ###        *                  *    ",
    "   *   *                    ### ###                                             ",
    "^    *                       #  # #     ^                    **   **         ",
    "        ^                    #  ###                         *  * *  *     ",
    "                           ####             ^                *     *          ",
    "             ### # # ###   #      #   ## ##  ###  #           *   *            ",
    "   *          #  ### ##    # ##  ###  # # #  ##   #      ^      *       * *      ",
    "              #  # # ###   #### #   # #   #  ###  @                      *  "
    };
    int y = (LINES > 14) ? (LINES / 2 - 6) : 0;
    int x = (COLS > 70) ? ((COLS - 70) / 2) : 0;

    attron(COLOR_PAIR(6) | A_BOLD);
    for (int row = 0; row < 10; row++) {
        mvprintw(y + row, x, "%s", banner[row]);
        refresh();
        napms(70);
     
    }
    attroff(COLOR_PAIR(6) | A_BOLD);

    attron(COLOR_PAIR(6));
    mvprintw(LINES - 5, COLS / 2 - 16,"Press S 2 start the game!");
    mvprintw(LINES - 5 + 1, COLS / 2 - 16,"Press Q 2 quit the game:( ");
    attroff(COLOR_PAIR(6));

    //проверка что изначально введет пользователь
    int start_ch;
    while (1) {
        start_ch = getch();
        if (start_ch == 's' || start_ch == 'S') {
            break;
        } 
        if (start_ch == 'q' || start_ch == 'Q') {
            endwin();
            return 0;
        }
    }
    //выбор уровня
    int level = 1;
    int menu_ch;
    while (1) {
        erase();
        attron(COLOR_PAIR(6));
         
        mvprintw(LINES / 2 - 3, COLS / 2 - 16, "Select wanted level :");
        if (level == 1) attron(A_REVERSE);
        mvprintw(LINES / 2 - 1, COLS / 2 - 10, "Level 1");
        if (level == 1) attroff(A_REVERSE);
        if (level == 2) attron(A_REVERSE);
        mvprintw(LINES / 2, COLS / 2 - 10, "Level 2");
        if (level == 2) attroff(A_REVERSE);
        if (level == 3) attron(A_REVERSE);
        mvprintw(LINES / 2 + 1, COLS / 2 - 10, "Level 3");
        if (level == 3) attroff(A_REVERSE);
        mvprintw(LINES / 2 + 3, COLS / 2 - 23, "Up/Down: move ^ v | Press space to start");;
        refresh();

        menu_ch = getch();
        if (menu_ch == KEY_UP) {
            level--;
            if (level < 1) level = 3;
        }
        if (menu_ch == KEY_DOWN) {
            level++;
            if (level > 3) level = 1;
        }
        if (menu_ch == ' ') break;
        
        attroff(COLOR_PAIR(6));

    }
    
    erase();
    attron(COLOR_PAIR(6));
    mvprintw(LINES / 2 - 4, COLS / 2 - 10, "HOW TO PLAY:");
    mvprintw(LINES / 2 - 2, COLS / 2 - 25, "@ (+1)  ! (+2)  + (+3) - catch these items!");
    mvprintw(LINES / 2 - 1, COLS / 2 - 25, "     F (-1)  - (-3)    - avoid deadlines & spills!");
    mvprintw(LINES / 2 + 1, COLS / 2 - 36, "Controls: A/D (left/right), W/Z (up/down), Q (quit), 0 (end game if u want)");
    mvprintw(LINES / 2 + 1, COLS / 2 - 36, "You must get '15' points from 1 level | '20' from 2 level | '25' from 3 level to win");
    mvprintw(LINES / 2 + 3, COLS / 2 - 15, "Press any key to start...");
    attroff(COLOR_PAIR(6));
    refresh();
    getch();

    erase();
    attron(COLOR_PAIR(6));
    for (int i = 3; i >= 1; i--) {
        erase();
        mvprintw(LINES / 2, COLS / 2 , "%d", i);
        refresh();
        napms(1000);
    }
    attroff(COLOR_PAIR(6));
    timeout(80);        //не ждем пока начнем двигать чашку а предметы сами будут падать
    srand(time(NULL));

    char items[5] = {'@', '!', '+', 'F', '-'};
    //char item массив с массивами
    int tick = 0;
    int item_x[5];
    int item_y[5];
    char item_ch[5];
    int score  = 0;
    int lives = 3;
    int game_over = 0;
    int fall_delay = 6;

    int ch = 0;
    
    int won;
    int target_score = 15;
    next_level_start:
        if (level == 1) fall_delay = 6; 
        if (level == 2) {fall_delay = 5; target_score = 20; };
        if (level == 3) {fall_delay = 4; target_score = 25; };

        won = 0;
        score = 0;
        lives = 3;
        game_over = 0;

        for (int i = 0; i < 5; i++) {
            item_x[i] = 0;
            item_y[i] = -1;
            item_ch[i] = items[rand() % 5];
        } 
    
    timeout(80);
    do {
       erase();

       //LINES встроенная переменная с текущей высотой терминала, COLS
       attron(COLOR_PAIR(6));
       mvprintw(LINES - 2, 0, "'@' - espresso +1; '!' - energy drink x2; '+' - croissant +3; 'F' - deadline -1; '-' - 'spilled coffee' -3");
       mvprintw(LINES - 1, 0, "A/D: move <=/=> | W/Z: move v/^ | 0: stop the game"); 
       mvprintw(0, 0, "YOUR SCORE : %d / %d", score, target_score);
       attroff(COLOR_PAIR(6));

       //запускаем рандом
       tick++;
       for (int i = 0; i < 5; i++) {
            if (item_y[i] < 0 && rand() % 23 == 0){
                item_x[i] = (COLS > 2) ? (rand() % (COLS-2)) + 1 : 0;
                item_y[i] = 0;
                item_ch[i] = items[rand() % 5];
            }
            if (item_y[i] >= 0) {
                if (tick % fall_delay == 0) {
                    item_y[i]++;
                }
            }

        //поймали чашкой
            if (item_y[i] == cup_y && item_x[i] >= cup_x && item_x[i] <= cup_x+5) {
                if (item_ch[i] == '@') score++;
                else if (item_ch[i] == '!') score *= 2;
                else if (item_ch[i] == '+') score += 3;
                else if (item_ch[i] == 'F') {
                    if (score == 0) {
                        game_over = 1;
                        break;
                    }
                    score -= 1;
                }
                else if (item_ch[i] == '-') {
                    if (score == 0) {
                        game_over = 1;
                        break;
                    }
                        score -= 3;
                }
                item_y[i] = -1;
            }

        //не поймали
            else if (item_y[i] >= LINES - 3) {
                if (item_ch[i] == 'F' || item_ch[i] == '-') {
                    score -= 0;
                } else if (item_ch[i] == '@' || item_ch[i] == '!' || item_ch[i] == '+'){
                    if (score > 0) {
                        score -= 0;
                    }
                    else {
                        score = 0;
                        game_over = 1;
                    }
                    lives -= 1;
                }
                
                item_y[i] = -1;
            }
            else {
                int pair = 0;
                if (item_ch[i] == 'F' || item_ch[i] == '-') pair = 2;
                else if (item_ch[i] == '@') pair = 3;
                else if (item_ch[i] == '+') pair = 4;
                else if (item_ch[i] == '!') pair = 5;

                if (pair > 0) attron(COLOR_PAIR(pair));
                mvprintw(item_y[i], item_x[i], "%c", item_ch[i]);
                if (pair > 0) attroff(COLOR_PAIR(pair));
            }
       }
       //перевод на след уровень
       if (score >= target_score) {won = 1; break ; };

       //движения
       if (ch  == 'd' || ch == 'D') {
        if (cup_x + 6 < COLS) {
            cup_x += 3;
        }
       }
       if (ch == 'a' || ch == 'A') {
        if (cup_x > 0) {
            cup_x -= 3;
        }
       }
       if (ch == 'w' || ch == 'W') {
        if (cup_y >= 2) {
            cup_y -= 2;
        } 
        else {
            cup_y = 0;
        }
       }
       if (ch == 'z' || ch == 'Z') {
        if (cup_y + 4 < LINES) {
            cup_y += 2;
        }
       }
       //проверка на размеры поля
       if (cup_x < 0) {
        cup_x = 0;
       }
       if (cup_x + 6 > COLS) {
        if (COLS >= 6) {
            cup_x = COLS - 6;
        } 
        else {
            cup_x = 0;
        }   
       }
       attron(COLOR_PAIR(6));
       mvprintw(1, 0, "YOUR LIVES:");
       attroff(COLOR_PAIR(6));

       int hearts_x = COLS - 10;
       if (hearts_x < 0) hearts_x = 0;
       mvprintw(0, hearts_x, "      ");
       attron(COLOR_PAIR(2) | A_BOLD);
       for (int h = 0; h < lives; h++){
        mvprintw(1, 13 + h*2, "\u2665");
       }
       attroff(COLOR_PAIR(2) |  A_BOLD);
       
       attron(COLOR_PAIR(6));
       mvprintw(cup_y, cup_x, "╰─♥─╯");
       attroff(COLOR_PAIR(6));
    
       if (lives <= 0 || game_over) {
        break;
       }

       refresh();
       ch = getch();
    } while(ch != 'q' && ch != 'Q' && ch != '0' && !won && !game_over);
     
    if (lives <= 0 || game_over) {
        nodelay(stdscr, FALSE);
        clear();
        refresh();
        attron(COLOR_PAIR(2) | A_BOLD);
        mvprintw(LINES / 2 - 1, (COLS - 18) / 2 , "    Game over.");
        mvprintw(LINES / 2 + 1, (COLS - 18) / 2, "  Your score : %d", score);
        mvprintw(LINES / 2 + 3, (COLS - 18) / 2, "Press space to exit...");
        attroff(COLOR_PAIR(2) | A_BOLD);
        refresh();
        while (getch() != ' ') {
        }
        endwin();
        return 0;
    }

    if (ch == '0') {
        nodelay(stdscr, FALSE);
        clear();
        attron(COLOR_PAIR(6) | A_BOLD);
        mvprintw(LINES / 2 - 1, (COLS - 24) / 2, "Game stopped by user (0)");
        mvprintw(LINES / 2 + 1, (COLS - 16) / 2, "Your score : %d", score);
        mvprintw(LINES / 2 + 3, (COLS - 22) / 2, "Press any key to exit...");
        attroff(COLOR_PAIR(6) | A_BOLD);
        refresh();
        getch();
        endwin();
        return 0;
    }
    
    while (1) {
    if (won) {
        nodelay(stdscr, FALSE);
        clear();
        attron(COLOR_PAIR(6) | A_BOLD);
        mvprintw(LINES / 2 - 1, (COLS - 24) / 2, "You won! Level %d is completed!", level);
        mvprintw(LINES / 2 + 1, (COLS - 16) / 2, "Your score : %d / %d", score, target_score);

        if (level < 3) {
            mvprintw(LINES / 2 + 3, (COLS - 52) / 2, "Press N/n to continue new level or Q/q to quit the game");
            attroff(COLOR_PAIR(6) | A_BOLD);
            refresh();
            
            int next_level = getch();
            if (next_level == 'n' || next_level == 'N') {
                level++;
                goto next_level_start;
            }
            else if (next_level == 'q' || next_level == 'Q') {
                endwin();
                return 0;
            }
         }
         else{
            attron(COLOR_PAIR(6) | A_BOLD);
            mvprintw(LINES / 2 + 4, (COLS - 32) / 2, "All 3 levels you got! Press any key...");
            refresh();
            getch();
            endwin();
            return 0;
         } 
        
    }
    }

    endwin();
    return 0;
}
