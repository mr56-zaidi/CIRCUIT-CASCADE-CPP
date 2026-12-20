//#include<iostream>
//#include<string>
//#include<cstring>
//#include<cstdlib>
//#include<ctime>
//#include<iomanip>
//#include<cstring>
//using namespace std;
//// ---------- Board ----------
//const int ROWS = 8;
//const int COLS = 8;
//const int CELLS = ROWS * COLS;          // 64
//
//// ---------- Tile types ----------
//const int STRAIGHT = 0;
//const int CORNER = 1;
//const int TEE = 2;                 // T-junction
//const int CROSS = 3;
//const int SOURCE = 4;                 // fixed
//const int BATTERY = 5;                 // fixed
//const int TILE_TYPES = 6;
//const char TILE_CODE[TILE_TYPES] = { 'I', 'L', 'T', 'X', 'S', 'B' };
//
//// ---------- Directions ----------
//const int DIRS = 4;
//const int UP = 0, RIGHT = 1, DOWN = 2, LEFT = 3;
//const int ROW_STEP[DIRS] = { -1, 0, 1, 0 };
//const int COL_STEP[DIRS] = { 0, 1, 0, -1 };
//const char DIR_LETTER[DIRS] = { 'U', 'R', 'D', 'L' };
//
//// Open sides of each tile at rotation 0, in the order UP, RIGHT, DOWN, LEFT.
//// A tile with rotation rot is open toward dir when BASE_OPEN[type][(dir - rot + 4) % 4] is true.
//const bool BASE_OPEN[TILE_TYPES][DIRS] = {
//{ true,  false, true,  false },   // STRAIGHT (rotation 0 = vertical)
//{ true,  true,  false, false },   // CORNER   (rotation 0 = up and right)
//{ true,  true,  true,  false },   // TEE      (rotation 0 = closed on the left)
//{ true,  true,  true,  true },   // CROSS
//{ true,  true,  true,  true },   // SOURCE
//{ true,  true,  true,  true }    // BATTERY
//};
//
//// ---------- Random tiles: chance out of 100 for STRAIGHT, CORNER, TEE, CROSS ----------
//const int GEN_WEIGHT[4] = { 30, 35, 25, 10 };
//
//// ---------- Rules ----------
//const int MAX_STAGES = 10;         // at most 10 cascade stages after one move
//const int MAX_MULTIPLIER = 3;          // stage multiplier: 1, 2, then 3 at most
//const int POINTS_PER_TILE = 10;
//const int POINTS_BATTERY = 100;
//const int BONUS_PER_MOVE = 10;         // victory bonus for each move left
//const int START_TRIES = 500;        // attempts to build a start board with no circuit
//
//// ---------- Levels ----------
//const int LEVELS = 3;
//const char LEVEL_NAME[LEVELS][20] = { "First Spark", "Twin Cells", "Power Grid" };
//const int LEVEL_MOVES[LEVELS] = { 25, 22, 20 };
//const int LEVEL_TARGET[LEVELS] = { 400, 1000, 1800 };
//const int LEVEL_HINTS[LEVELS] = { 3, 3, 2 };
//// '?' = random tile, 'S' = source, 'B' = battery
//const char LEVEL_LAYOUT[LEVELS][ROWS][COLS + 1] = {
//{ "????????", "????????", "????????", "S??????B", "????????", "????????", "????????", "????????" },
//{ "???????B", "????????", "????????", "????????", "S???????", "????????", "????????", "???????B" },
//{ "B??????B", "????????", "????????", "???S????", "????????", "????????", "????????", "???B????" }
//};
//
//// ---------- High scores ----------
//const int MAX_SCORES = 5;
//const int NAME_SIZE = 21;              // 20 characters + '\0'
//
//// ---------- Text input ----------
//const int LINE_SIZE = 200;
//const int MAX_TOKENS = 6;
//const int TOKEN_SIZE = 20;
//
//// ---------- Test boards (for testing only) ----------
//// Set DEV_TEST to 1, 2, 3 or 4 to start every level with test board V1 to V4
//// instead of random tiles. Set it back to 0 before you submit.
//// Each cell is 2 characters: the tile code, then its rotation (0 to 3).
//const int DEV_TEST = 0;
//const char TEST_BOARD[4][ROWS][2 * COLS + 1] = {
//{ // V1
//"I0I2I2L1T0T1L3X2",
//"T3L2I0L3L3L1T1L1",
//"I1L1I2T1L3X2T2L3",
//"S0I1I1I0I1I1I1B0",
//"L1L1T2X3L2X3L1L2",
//"T0L0I0I0L1T0X1L1",
//"I0L0I2L1L0I0I0I0",
//"L2I1X1T0L0L1I0L0" },
//{ // V2
//"I0I2I2L1T0T1L3X2",
//"T3L2I0L3L3L1T1L1",
//"I1L1I2I1L3X2T2L3",
//"S0I1I1I0I1I1I1B0",
//"L1L1T2X3L2X3L1L2",
//"T0L0I0I0L1T0X1L1",
//"I0L0I2L1L0I0I0I0",
//"L2I1X1T0L0L1I0L0" },
//{ // V3
//"L3T3L3L3I1L3B0L1",
//"I3X3T1X3L1I2I0X3",
//"I3X3L0I1L3I1I0L3",
//"S0I1I1I0I1I1T2T3",
//"I3T1T3L0L1T2I0X1",
//"I1L0T3L2T0I1I0I0",
//"I1L2L1T0I2I3I0X1",
//"T1T1I0T3L2I0B0L1" },
//{ // V4
//"T0L3T0I3L2T1I3B0",
//"L2I3I2L3L2L1T2T2",
//"I3X1L3I0L1I2T2X1",
//"L3L3I2L1I3L0I3L0",
//"S0I1L1T1I0L1I2L3",
//"L1T2I0I2L2I1X1L2",
//"L3I1L3L2L0L3L1L3",
//"T1X2T3T3I1L3L1L2" }
//};
//
//char high_names[MAX_SCORES][NAME_SIZE];
//int high_scores[MAX_SCORES];
//int high_levels[MAX_SCORES];
//
//int high_count = 0;
//int main() {
//	bool isalpha = false;
//	bool ischaracter = false;
//	bool isnum = false;
//	bool isspace = false;
//	cout << " =============================================================" << endl;
//	cout << "              \033[33m  C I R C U I T  C A S C A D E\033[0m" << endl;
//	cout << "    Connenct the source to the batteries. Trigger cascades." << endl;
//	cout << " =============================================================" << endl;
//	char name[NAME_SIZE];
//	cout << " Enter your name : ";
//	cin.getline(name, NAME_SIZE);
//	int len = strlen(name);
//	while (len < 1 && len>20) {
//		cout << " The length must be between 1 and 20";
//		cin >> name;
//	}
//	for (int i = 0; i < len; i++) {
//		if (name[i] >= 65 && name[i] <= 90) {
//			isalpha = true;
//		}
//		else if (name[i] >= 97 && name[i] <= 122) {
//			isalpha = true;
//		}
//		else if (name[i] >= 48 && name[i] <= 57) {
//			isnum = true;
//		}
//		else if (name[i] == 32) {
//			isspace = true;
//		}
//		else {
//			ischaracter = true;
//		}
//	}
//	while (!isalpha || ischaracter) {
//		cout << " Invalid name. Use 1 to 20 letters,digits or spaces, with atleast one letter." << endl;
//		cout << " Enter the name again : ";
//		cin.getline(name, NAME_SIZE);
//		int len = strlen(name);
//		isalpha = false;
//		ischaracter = false;
//		for (int i = 0; i < len; i++) {
//			if (name[i] >= 65 && name[i] <= 90) {
//				isalpha = true;
//			}
//			else if (name[i] >= 97 && name[i] <= 122) {
//				isalpha = true;
//			}
//			else if (name[i] >= 48 && name[i] <= 57) {
//				continue;
//			}
//			else if (name[i] == 32) {
//				continue;
//			}
//			else {
//				ischaracter = true;
//			}
//		}
//	}
//	cout << " Welcome , " << name << " !" << endl;
//	char choice[500];
//	cout << "\n Main Menu : " << endl;
//	cout << "  1  Play a level\n  2  How to play\n  3  High scores\n  0  Exit" << endl;
//	bool is_valid_choice = false;
//	int choice_number;
//	while (is_valid_choice == false)
//	{
//		cout << " Choice: ";
//		cin.getline(choice, 500);
//		int length = strlen(choice);
//		int index = 0;
//		choice_number = 0;
//		bool has_digit = false;
//		while (choice[index] == ' ') {
//			index++;
//		}
//		while (choice[index] >= '0' && choice[index] <= '9') {
//			choice_number = choice_number * 10 + (choice[index] - '0');
//			has_digit = true;
//			index++;
//		}
//		while (choice[index] == ' ') {
//			index++;
//		}
//		if (has_digit == false || choice[index] != '\0') {
//			cout << "   Please type a number." << endl;
//		}
//		else if (choice_number < 0 || choice_number > 3) {
//			cout << "   Please enter a choice only a number from 0 to 3." << endl;
//		}
//		else {
//			is_valid_choice = true;
//		}
//	}
//	char level[500];
//	while (choice_number != 0) {
//		if (choice_number == 0) {
//			return 0;
//			break;
//		}
//		else if (choice_number == 2) {
//			cout << " The board is an 8 x 8 grid of wire tiles.Energy leaves the source S and\n" << endl;
//			cout << " flows along wires.Two tiles connect only when both have an arm on the shared side." << endl;
//			cout << " Rotate or swap tiles to build a path from S to a battery B. " << endl << endl;
//			cout << " When a battery is powered you complete a CIRCUIT :" << endl;
//			cout << " -every powered wire tile is removed and replaced by a new random tile;" << endl;
//			cout << " -points = tiles x 10 x stage multiplier + 100 for each powered battery;" << endl;
//			cout << " -if the new tiles form another circuit, it is a CASCADE : the next stage" << endl;
//			cout << " scores again with a bigger multiplier(x2, then x3 at most), up to 10 stages." << endl << endl;
//			cout << " Each rotate or swap uses one move.Hints and help are free." << endl;
//			cout << " Reach the target score before your moves run out to win the level." << endl;
//			cout << " Moves you have left give a bonus of 10 points each." << endl << endl << endl;
//			cout << " COMMANDS(capital or small letters both work)" << endl;
//			cout << " R row col          Rotate a tile a quarter turn clockwise.Example: R 4 2" << endl;
//			cout << " S row col dir      Swap a tile with its neighbour U, D, L or R.Example : S 4 2 R" << endl;
//			cout << " H                  Hint : suggests a good move(limited, does not use a move)" << endl;
//			cout << " HELP               Show this list" << endl;
//			cout << " Q                  Quit the level(asks to confirm)" << endl << endl;
//			cout << " SYMBOLS" << endl;
//			cout << " S = source(energy starts here)     B = battery(connect it to score)" << endl;
//			cout << "| and -= straight wire + = corner, T - junction or cross   * = powered wire" << endl;
//			cout << " Yellow = powered.White = connected, no power.Red arm = powered but leads nowhere." << endl;
//			cout << " Two tiles connect only when BOTH have an arm on the side they share." << endl;
//		}
//		else if (choice_number == 3) {
//			//printing the high scores.
//			if (high_count == 0) {
//				cout << " No Level completed yet" << endl;
//			}
//			else {
//				cout << "\nHIGH SCORES" << endl;
//				cout << setw(15) << " Rank" << setw(15) << " Name" << setw(10) << " Scores" << setw(10) << " Level" << endl << endl;
//				for (int i = 0; i < high_count; i++) {
//					cout << setw(15) << i + 1 << setw(15) << high_names[i] << setw(10) << high_scores[i] << setw(10) << high_levels[i] << endl;
//				}
//			}
//		}
//		else if (choice_number == 1) {
//			char level[500];
//			srand(time(0));
//			cout << "\n CHOOSE A LEVEL : " << endl;
//			cout << "  1 First Spark    move 25    target 400    hints 3\n  2 Twins cell    moves 22    target 1000    hints 3;" << endl;
//			cout << "  3 Power grid    moves 20    target 1800    hints 2\n  0 Back" << endl;
//			bool is_valid_level = false;
//			int level_number;
//			while (is_valid_level == false)
//			{
//				cout << " Choice: ";
//				cin.getline(level, 500);
//				int length = strlen(level);
//				int l_index = 0;
//				level_number = 0;
//				bool has_digit = false;
//				while (level[l_index] == ' ') {
//					l_index++;
//				}
//				while (level[l_index] >= '0' && level[l_index] <= '9') {
//					level_number = level_number * 10 + (level[l_index] - '0');
//					has_digit = true;
//					l_index++;
//				}
//				while (level[l_index] == ' ') {
//					l_index++;
//				}
//				if (has_digit == false || level[l_index] != '\0') {
//					cout << "   Please type a number." << endl;
//				}
//				else if (level_number < 0 || level_number > 3) {
//					cout << "   Please enter a choice only a number from 0 to 3." << endl;
//				}
//				else {
//					is_valid_level = true;
//				}
//			}
//			char cmd[LINE_SIZE];
//			bool level_complete = false;
//			bool quit_level = false;
//			while (level_number != 0 && quit_level==false && level_complete == false) {
//				int moves_left = 0, hints_left = 0, score = 0;
//				char arr[ROWS][COLS] = {};
//				int type[ROWS][COLS] = {};
//				int rot[ROWS][COLS] = { 0 };
//				bool powered[ROWS][COLS];
//
//				//setting the board layouts
//
//				if (level_number == 1) {
//					moves_left = 25, score = 0, hints_left = 3;
//					arr[3][0] = 'S';
//					arr[3][7] = 'B';
//				}
//				else if (level_number == 2) {
//					moves_left = 22;
//					score = 0, hints_left = 3;
//					arr[4][0] = 'S';
//					arr[0][7] = 'B';
//					arr[7][7] = 'B';
//				}
//				else if (level_number == 3) {
//					moves_left = 20;
//					score = 0, hints_left = 2;
//					arr[3][3] = 'S';
//					arr[0][0] = 'B';
//					arr[0][7] = 'B';
//					arr[7][3] = 'B';
//				}
//				// random pick of tiles
//				int tries = 0;
//				int powered_batteries = 1;
//				while (tries <= START_TRIES && powered_batteries > 0) {
//					for (int i = 0; i < ROWS; i++) {
//						for (int j = 0; j < COLS; j++) {
//							if (arr[i][j] != 'S' && arr[i][j] != 'B') {
//								int pick = rand() % 100;
//								if (pick < 30)
//									arr[i][j] = 'I';
//								else if (pick < 65)
//									arr[i][j] = 'L';
//								else if (pick < 90)
//									arr[i][j] = 'T';
//								else
//									arr[i][j] = 'X';
//							}
//						}
//					}
//					// choose the random type of tile
//					for (int i = 0; i < ROWS; i++) {
//						for (int j = 0; j < COLS; j++) {
//							if (arr[i][j] == 'I')
//								type[i][j] = 0;
//							else if (arr[i][j] == 'L')
//								type[i][j] = 1;
//							else if (arr[i][j] == 'T')
//								type[i][j] = 2;
//							else if (arr[i][j] == 'X')
//								type[i][j] = 3;
//							else if (arr[i][j] == 'S')
//								type[i][j] = 4;
//							else if (arr[i][j] == 'B')
//								type[i][j] = 5;
//						}
//					}
//					// choose the random rotation of tiles
//					for (int i = 0; i < ROWS; i++) {
//						for (int j = 0; j < COLS; j++) {
//							if (arr[i][j] == 'S' || arr[i][j] == 'B' || arr[i][j] == 'X') {
//								rot[i][j] = 0;
//							}
//							else
//								rot[i][j] = rand() % 4;
//						}
//					}
//					// Checking the powered network
//					bool source_found = false;
//					int source_row, source_col;
//					for (int r = 0; r < 8; r++) {
//						for (int c = 0; c < 8; c++) {
//							powered[r][c] = false;
//							if (arr[r][c] == 'S') {
//								source_row = r;
//								source_col = c;
//								source_found = true;
//								powered[source_row][source_col] = true;
//							}
//						}
//					}
//					int queue[CELLS][2];
//					int head = 0, tail = 0;
//					queue[tail][0] = source_row;
//					queue[tail][1] = source_col;
//					tail++;
//					while (head < tail) {
//						int r = queue[head][0];
//						int c = queue[head][1];
//						head++;
//						for (int d = 0; d < 4; d++) {
//							int nr = r + ROW_STEP[d];
//							int nc = c + COL_STEP[d];
//							if (nr >= 0 && nr < 8 && nc >= 0 && nc < 8) {
//								int opposite = (d + 2) % 4;
//								bool current_open = BASE_OPEN[type[r][c]][(d - rot[r][c] + 4) % 4];
//								bool neighbour_open = BASE_OPEN[type[nr][nc]][(opposite - rot[nr][nc] + 4) % 4];
//								if (current_open && neighbour_open && powered[nr][nc] == false) {
//									powered[nr][nc] = true;
//									queue[tail][0] = nr;
//									queue[tail][1] = nc;
//									tail++;
//								}
//							}
//						}
//					}
//					int powered_wires = 0;
//					powered_batteries = 0;
//					for (int r = 0; r < ROWS; r++) {
//						for (int c = 0; c < COLS; c++) {
//							if (powered[r][c] == true) {
//								if (arr[r][c] == 'B')
//									powered_batteries++;
//								else if (arr[r][c] != 'S' && arr[r][c] != 'B')
//									powered_wires++;
//							}
//						}
//					}
//				}
//				cout << endl;
//				int cascades = 0;
//				int best_stage = 0;
//				while (quit_level==false && level_complete == false) {
//					while (moves_left > 0 && score < LEVEL_TARGET[level_number - 1] && level_complete == false && cmd != "Q") {
//						bool source_found = false;
//						int source_row, source_col;
//						for (int r = 0; r < 8; r++) {
//							for (int c = 0; c < 8; c++) {
//								powered[r][c] = false;
//								if (arr[r][c] == 'S') {
//									source_row = r;
//									source_col = c;
//									source_found = true;
//									powered[source_row][source_col] = true;
//								}
//							}
//						}
//						int queue[CELLS][2];
//						int head = 0, tail = 0;
//						queue[tail][0] = source_row;
//						queue[tail][1] = source_col;
//						tail++;
//						while (head < tail) {
//							int r = queue[head][0];
//							int c = queue[head][1];
//							head++;
//							for (int d = 0; d < 4; d++) {
//								int nr = r + ROW_STEP[d];
//								int nc = c + COL_STEP[d];
//								if (nr >= 0 && nr < 8 && nc >= 0 && nc < 8) {
//									int opposite = (d + 2) % 4;
//									bool current_open = BASE_OPEN[type[r][c]][(d - rot[r][c] + 4) % 4];
//									bool neighbour_open = BASE_OPEN[type[nr][nc]][(opposite - rot[nr][nc] + 4) % 4];
//									if (current_open && neighbour_open && powered[nr][nc] == false) {
//										powered[nr][nc] = true;
//										queue[tail][0] = nr;
//										queue[tail][1] = nc;
//										tail++;
//									}
//								}
//							}
//						}
//						int powered_wires = 0;
//						powered_batteries = 0;
//						for (int r = 0; r < ROWS; r++) {
//							for (int c = 0; c < COLS; c++) {
//								if (powered[r][c] == true) {
//									if (arr[r][c] == 'B')
//										powered_batteries++;
//									else if (arr[r][c] != 'S' && arr[r][c] != 'B')
//										powered_wires++;
//								}
//							}
//						}
//
//						//printing the board
//
//						bool accepted_move = false;
//						cout << " \n=======================================================" << endl;
//						cout << "   LEVEL: " << level_number << LEVEL_NAME[level_number - 1] << "         Player: " << name << endl;
//						cout << "   Moves Left: " << moves_left << "/" << LEVEL_MOVES[level_number - 1] << "     Score: \033[33m" << score << "/" << LEVEL_TARGET[level_number - 1] << "\033[0m     Hints: " << hints_left << endl;
//						cout << " =======================================================" << endl;
//						cout << "        ";
//						for (int i = 0; i < 8; i++) {
//							cout << "\033[36m" << i + 1 << "    \033[0m";
//						}
//						cout << endl;
//						for (int i = 0; i < 8; i++) {
//							cout << "      ";
//						}
//						cout << endl;
//						for (int i = 0;i < 8;i++) {
//							cout << "     ";
//							for (int j = 0;j < 8;j++) {
//								if (arr[i][j] == 'I') {
//									if (rot[i][j] == 0 || rot[i][j] == 2)
//										if (powered[i][j] == true)
//											cout << "  \033[33m|\033[0m  ";
//										else
//											cout << "  |  ";
//									else if (rot[i][j] == 1 || rot[i][j] == 3)
//										cout << "     ";
//								}
//								else if (arr[i][j] == 'L') {
//									if (rot[i][j] == 0 || rot[i][j] == 3)
//										if (powered[i][j] == true)
//											cout << "  \033[33m|\033[0m  ";
//										else
//											cout << "  |  ";
//									else if (rot[i][j] == 1 || rot[i][j] == 2)
//										cout << "     ";
//								}
//								else if (arr[i][j] == 'T') {
//									if (rot[i][j] == 0 || rot[i][j] == 2 || rot[i][j] == 3)
//										if (powered[i][j] == true)
//											cout << "  \033[33m|\033[0m  ";
//										else
//											cout << "  |  ";
//									else if (rot[i][j] == 1)
//										cout << "     ";
//								}
//								else if (arr[i][j] == 'X' || arr[i][j] == 'S' || arr[i][j] == 'B') {
//									if (rot[i][j] == 0 || rot[i][j] == 2 || rot[i][j] == 3 || rot[i][j] == 1)
//										if (powered[i][j] == true)
//											cout << "  \033[33m|\033[0m  ";
//										else
//											cout << "  |  ";
//								}
//							}
//							cout << "     ";
//							cout << endl;
//							cout << "  " << "\033[36m" << i + 1 << "\033[0m" << "  ";
//							for (int j = 0;j < 8;j++) {
//								if (arr[i][j] == 'I') {
//									if (rot[i][j] == 0 || rot[i][j] == 2) {
//										if (powered[i][j] == true)
//											cout << "\033[33m" << "  *  " << "\033[0m";
//										else
//											cout << "  |  ";
//									}
//									else if (rot[i][j] == 1 || rot[i][j] == 3) {
//										if (powered[i][j] == true)
//											cout << "\033[33m" << "--*--" << "\033[0m";
//										else
//											cout << "-----";
//									}
//
//								}
//								else if (arr[i][j] == 'L') {
//									if (rot[i][j] == 0 || rot[i][j] == 1) {
//										if (powered[i][j] == true)
//											cout << "\033[33m" << "  *--" << "\033[0m";
//										else
//											cout << "  +--";
//									}
//									else if (rot[i][j] == 2 || rot[i][j] == 3) {
//										if (powered[i][j] == true)
//											cout << "\033[33m" << "--*  " << "\033[0m";
//										else
//											cout << "--+  ";
//									}
//								}
//								else if (arr[i][j] == 'T') {
//									if (rot[i][j] == 1 || rot[i][j] == 3) {
//										if (powered[i][j] == true)
//											cout << "\033[33m" << "--*--" << "\033[0m";
//										else
//											cout << "--+--";
//									}
//									else if (rot[i][j] == 0) {
//										if (powered[i][j] == true)
//											cout << "\033[33m" << "  *--" << "\033[0m";
//										else
//											cout << "  +--";
//									}
//									else if (rot[i][j] == 2) {
//										if (powered[i][j] == true)
//											cout << "\033[33m" << "--*  " << "\033[0m";
//										else
//											cout << "--+  ";
//									}
//
//								}
//								else if (arr[i][j] == 'S') {
//									if (rot[i][j] == 0)
//										cout << "\033[33m--\033[0m\033[45mS\033[0m\033[33m--\033[0m";
//
//								}
//								else if (arr[i][j] == 'B') {
//									if (rot[i][j] == 0)
//										cout << "--\033[45mB\033[0m--";
//								}
//								else if (arr[i][j] == 'X') {
//									if (rot[i][j] == 0 || rot[i][j] == 2 || rot[i][j] == 3 || rot[i][j] == 1) {
//										if (powered[i][j] == true)
//											cout << "\033[33m" << "--*--" << "\033[0m";
//										else
//											cout << "--+--";
//									}
//								}
//							}
//							cout << "  " << "\033[36m" << i + 1 << "\033[0m" << "  ";
//							cout << endl;
//							cout << "     ";
//							for (int j = 0;j < 8;j++) {
//								if (arr[i][j] == 'I') {
//									if (rot[i][j] == 0 || rot[i][j] == 2)
//										if (powered[i][j] == true)
//											cout << "  \033[33m|\033[0m  ";
//										else
//											cout << "  |  ";
//									else if (rot[i][j] == 1 || rot[i][j] == 3)
//										cout << "     ";
//								}
//								else if (arr[i][j] == 'L') {
//									if (rot[i][j] == 1 || rot[i][j] == 2)
//										if (powered[i][j] == true)
//											cout << "  \033[33m|\033[0m  ";
//										else
//											cout << "  |  ";
//									else if (rot[i][j] == 0 || rot[i][j] == 3)
//										cout << "     ";
//								}
//								else if (arr[i][j] == 'T') {
//									if (rot[i][j] == 0 || rot[i][j] == 2 || rot[i][j] == 1)
//										if (powered[i][j] == true)
//											cout << "  \033[33m|\033[0m  ";
//										else
//											cout << "  |  ";
//									else if (rot[i][j] == 3)
//										cout << "     ";
//								}
//								else if (arr[i][j] == 'X' || arr[i][j] == 'S' || arr[i][j] == 'B') {
//									if (rot[i][j] == 0 || rot[i][j] == 2 || rot[i][j] == 3 || rot[i][j] == 1)
//										if (powered[i][j] == true)
//											cout << "  \033[33m|\033[0m  ";
//										else
//											cout << "  |  ";
//								}
//							}
//							cout << "     ";
//							cout << endl;
//
//
//						}
//						for (int j = 0;j < 8;j++) {
//							if (j == 0) {
//								cout << "     ";
//							}
//							cout << "  " << "\033[36m" << j + 1 << "\033[0m" << "  ";
//						}
//						cout << endl;
//
//						// Command handling
//
//						cout << "\n  OK.Build a path from source to battery." << endl;
//						cout << "\n  Commands: R row col | S row col U/D/L/R | H = hint | HELP | Q = quit " << endl;
//						cout << "  > ";
//						cin.getline(cmd, LINE_SIZE);
//
//						// Split the command into words[MAX_TOKENS][TOKEN_SIZE].
//						char words[MAX_TOKENS][TOKEN_SIZE] = {};
//
//						int w_count = 0;
//						int char_index = 0;
//
//						bool too_many_tokens = false;
//						bool token_too_long = false;
//
//						for (int i = 0; cmd[i] != '\0'; i++) {
//							if (cmd[i] == ' ' || cmd[i] == '\t') {
//								if (char_index > 0) {
//									words[w_count][char_index] = '\0';
//
//									w_count++;
//									char_index = 0;
//								}
//							}
//							else {
//								if (w_count >= MAX_TOKENS) {
//									too_many_tokens = true;
//									break;
//								}
//								if (char_index >= TOKEN_SIZE - 1) {
//									token_too_long = true;
//									continue;
//								}
//
//								char ch = cmd[i];
//								if (ch >= 'a' && ch <= 'z') {
//									ch = ch - 32;
//								}
//								words[w_count][char_index] = ch;
//								char_index++;
//							}
//						}
//						if (char_index > 0) {
//							words[w_count][char_index] = '\0';
//							w_count++;
//						}
//						if (too_many_tokens)
//							cout << " \033[31m Too many command words.\033[0m\n";
//						else if (token_too_long)
//							cout << "  \033[31mA command word is too long.\033[0m\n";
//						else if (w_count == 0) {
//							cout << " \033[31m Type a command. Help show a list.";
//						}
//						// 1. Rotate
//						else if (strcmp(words[0], "R") == 0 || strcmp(words[0], "ROTATE") == 0) {
//							if (w_count != 3 || strlen(words[1]) != 1 || strlen(words[2]) != 1 || (words[1][0] < '0' || words[1][0] > '9') || (words[2][0] < '0' || words[2][0] > '9'))
//								cout << " \033[31m Usage: R row col.  (Example: R 4 3) \033[0m";
//							else {
//								int r = words[1][0] - '0' - 1;
//								int c = words[2][0] - '0' - 1;
//								if (r < 0 || r >= 8 || c < 0 || c >= 8) {
//									cout << " \033[31m Row and column must be 1 to 8.\033[0m" << endl;
//								}
//								else if (type[r][c] == 4 || type[r][c] == 5) {
//									cout << "  \033[31mFixed tiles cannot be rotated.\033[0m" << endl;
//								}
//								else if (type[r][c] == 3) {
//									cout << "  \033[31mCross tiles look the same in every direction.\033[0m" << endl;
//								}
//								else {
//									rot[r][c] = (rot[r][c] + 1) % 4;
//									moves_left--;
//									accepted_move = true;
//									cout << "  Rotated the tile at row " << ++r << " and at column " << ++c << ". ";
//								}
//							}
//						}
//						// 2. SWAP
//						else if (strcmp(words[0], "S") == 0 || strcmp(words[0], "SWAP") == 0) {
//							if (w_count != 4 || strlen(words[1]) != 1 || strlen(words[2]) != 1 || (words[1][0] < '0' || words[1][0] > '9') || (words[2][0] < '0' || words[2][0] > '9'))
//								cout << " \033[31mUsage: S row col U/D/R/L.    (Eample: S 5 4 R)\033[0m";
//							else if (strcmp(words[3], "U") != 0 && strcmp(words[3], "UP") != 0 && strcmp(words[3], "D") != 0 && strcmp(words[3], "DOWN") != 0 &&
//								strcmp(words[3], "R") != 0 && strcmp(words[3], "RIGHT") != 0 && strcmp(words[3], "L") != 0 && strcmp(words[3], "LEFT") != 0) {
//								cout << "\033[31m Invalid direction. Use U, D, L or R.\033[0m\n";
//							}
//							else {
//								int r = words[1][0] - '0' - 1;
//								int c = words[2][0] - '0' - 1;
//								int d;
//								if (strcmp(words[3], "U") == 0 || strcmp(words[3], "UP") == 0)
//									d = 0;
//								else if (strcmp(words[3], "R") == 0 || strcmp(words[3], "RIGHT") == 0)
//									d = 1;
//								else if (strcmp(words[3], "D") == 0 || strcmp(words[3], "DOWN") == 0)
//									d = 2;
//								else if (strcmp(words[3], "L") == 0 || strcmp(words[3], "LEFT") == 0)
//									d = 3;
//								int nr = r + ROW_STEP[d];
//								int nc = c + COL_STEP[d];
//								if (r < 0 || r >= 8 || c < 0 || c >= 8 || nr < 0 || nr >= 8 || nc < 0 || nc >= 8) {
//									cout << " \033[31m Both tiles must be on the board.\033[0m" << endl;
//								}
//								else if (type[r][c] >= 4 || type[nr][nc] >= 4) {
//									cout << " \033[31m Fixed tiles cannot be swapped.\033[0m" << endl;
//								}
//								else if (type[r][c] == type[nr][nc] && rot[r][c] == rot[nr][nc]) {
//									cout << " \033[31m Tiles are identical.\033[0m" << endl;
//								}
//								else {
//									char tempType = arr[r][c];
//									arr[r][c] = arr[nr][nc];
//									arr[nr][nc] = tempType;
//									int tempRot = rot[r][c];
//									rot[r][c] = rot[nr][nc];
//									rot[nr][nc] = tempRot;
//									int temp = type[r][c];
//									type[r][c] = type[nr][nc];
//									type[nr][nc] = temp;
//									moves_left--;
//									cout << "  Swapped the tile at row " << ++r << " and at column " << ++c << ". ";
//									accepted_move = true;
//								}
//							}
//						}
//						// 3. HINT
//						else if (strcmp(words[0], "H") == 0 || strcmp(words[0], "HINT") == 0) {
//							if (w_count != 1) {
//								cout << "  Usage: H.\n";
//							}
//							else if (hints_left == 0) {
//								cout << "  No hints left.\n" << endl;
//							}
//							else {
//								hints_left--;
//								// hint logic
//								int temp_type[ROWS][COLS] = {};
//								int temp_rot[ROWS][COLS] = {};
//								int temp_powered[ROWS][COLS] = {};
//
//								bool source_found = false;
//								int source_row, source_col;
//								for (int r = 0; r < 8; r++) {
//									for (int c = 0; c < 8; c++) {
//										powered[r][c] = false;
//										if (arr[r][c] == 'S') {
//											source_row = r;
//											source_col = c;
//											source_found = true;
//											powered[source_row][source_col] = true;
//										}
//									}
//								}
//								int queue[CELLS][2];
//								int head = 0, tail = 0;
//								queue[tail][0] = source_row;
//								queue[tail][1] = source_col;
//								tail++;
//								while (head < tail) {
//									int r = queue[head][0];
//									int c = queue[head][1];
//									head++;
//									for (int d = 0; d < 4; d++) {
//										int nr = r + ROW_STEP[d];
//										int nc = c + COL_STEP[d];
//										if (nr >= 0 && nr < 8 && nc >= 0 && nc < 8) {
//											int opposite = (d + 2) % 4;
//											bool current_open = BASE_OPEN[type[r][c]][(d - rot[r][c] + 4) % 4];
//											bool neighbour_open = BASE_OPEN[type[nr][nc]][(opposite - rot[nr][nc] + 4) % 4];
//											if (current_open && neighbour_open && powered[nr][nc] == false) {
//												powered[nr][nc] = true;
//												queue[tail][0] = nr;
//												queue[tail][1] = nc;
//												tail++;
//											}
//										}
//									}
//								}
//								int powered_wires = 0;
//								powered_batteries = 0;
//								for (int r = 0; r < ROWS; r++) {
//									for (int c = 0; c < COLS; c++) {
//										if (powered[r][c] == true) {
//											if (arr[r][c] == 'B')
//												powered_batteries++;
//											else if (arr[r][c] != 'S' && arr[r][c] != 'B')
//												powered_wires++;
//										}
//									}
//								}
//								int current_wires = powered_wires;
//								int best_wires = current_wires;
//								int best_row = -1;
//								int best_col = -1;
//								int best_action = -1;
//								bool found_circuit = false;
//								for (int r = 0; r < ROWS; r++) {
//									for (int c = 0; c < COLS; c++) {
//										if (found_circuit == false && type[r][c] != 4 && type[r][c] != 5 && type[r][c] != 3) {
//											for (int i = 0; i < ROWS; i++) {
//												for (int j = 0; j < COLS; j++) {
//													temp_type[i][j] = type[i][j];
//													temp_rot[i][j] = rot[i][j];
//													temp_powered[i][j] = powered[i][j];
//												}
//											}
//											temp_rot[r][c] = (temp_rot[r][c] + 1) % 4;
//											bool source_found = false;
//											int source_row, source_col;
//											for (int r = 0; r < 8; r++) {
//												for (int c = 0; c < 8; c++) {
//													temp_powered[r][c] = false;
//													if (temp_type[r][c] == 4) {
//														source_row = r;
//														source_col = c;
//														source_found = true;
//														temp_powered[source_row][source_col] = true;
//													}
//												}
//											}
//											int queue[CELLS][2];
//											int head = 0, tail = 0;
//											queue[tail][0] = source_row;
//											queue[tail][1] = source_col;
//											tail++;
//											while (head < tail) {
//												int r = queue[head][0];
//												int c = queue[head][1];
//												head++;
//												for (int d = 0; d < 4; d++) {
//													int nr = r + ROW_STEP[d];
//													int nc = c + COL_STEP[d];
//													if (nr >= 0 && nr < 8 && nc >= 0 && nc < 8) {
//														int opposite = (d + 2) % 4;
//														bool current_open = BASE_OPEN[temp_type[r][c]][(d - temp_rot[r][c] + 4) % 4];
//														bool neighbour_open = BASE_OPEN[temp_type[nr][nc]][(opposite - temp_rot[nr][nc] + 4) % 4];
//														if (current_open && neighbour_open && temp_powered[nr][nc] == false) {
//															temp_powered[nr][nc] = true;
//															queue[tail][0] = nr;
//															queue[tail][1] = nc;
//															tail++;
//														}
//													}
//												}
//											}
//											int temp_powered_wires = 0;
//											int temp_powered_batteries = 0;
//											for (int r = 0; r < ROWS; r++) {
//												for (int c = 0; c < COLS; c++) {
//													if (temp_powered[r][c] == true) {
//														if (temp_type[r][c] == 5)
//															temp_powered_batteries++;
//														else if (temp_type[r][c] != 4 && temp_type[r][c] != 5)
//															temp_powered_wires++;
//													}
//												}
//											}
//											int new_wires = temp_powered_wires;
//											int new_batteries = temp_powered_batteries;
//											if (new_batteries > 0) {
//												best_row = r;
//												best_col = c;
//												best_action = 0;
//												found_circuit = true;
//											}
//											else if (new_wires > best_wires) {
//												best_wires = new_wires;
//												best_row = r;
//												best_col = c;
//												best_action = 0;
//											}
//										}
//										if (found_circuit == false && c + 1 < 8 && type[r][c] != 4 && type[r][c] != 5 && type[r][c] != type[r][c + 1] && rot[r][c] != rot[r][c + 1]) {
//											for (int i = 0; i < ROWS; i++) {
//												for (int j = 0; j < COLS; j++) {
//													temp_type[i][j] = type[i][j];
//													temp_rot[i][j] = rot[i][j];
//													temp_powered[i][j] = powered[i][j];
//												}
//											}
//											int swapRot = temp_rot[r][c];
//											temp_rot[r][c] = temp_rot[r][c + 1];
//											temp_rot[r][c + 1] = swapRot;
//											int swapType = temp_type[r][c];
//											temp_type[r][c] = temp_type[r][c + 1];
//											temp_type[r][c + 1] = swapType;
//											bool source_found = false;
//											int source_row, source_col;
//											for (int r = 0; r < 8; r++) {
//												for (int c = 0; c < 8; c++) {
//													temp_powered[r][c] = false;
//													if (temp_type[r][c] == 4) {
//														source_row = r;
//														source_col = c;
//														source_found = true;
//														temp_powered[source_row][source_col] = true;
//													}
//												}
//											}
//											int queue[CELLS][2];
//											int head = 0, tail = 0;
//											queue[tail][0] = source_row;
//											queue[tail][1] = source_col;
//											tail++;
//											while (head < tail) {
//												int r = queue[head][0];
//												int c = queue[head][1];
//												head++;
//												for (int d = 0; d < 4; d++) {
//													int nr = r + ROW_STEP[d];
//													int nc = c + COL_STEP[d];
//													if (nr >= 0 && nr < 8 && nc >= 0 && nc < 8) {
//														int opposite = (d + 2) % 4;
//														bool current_open = BASE_OPEN[temp_type[r][c]][(d - temp_rot[r][c] + 4) % 4];
//														bool neighbour_open = BASE_OPEN[temp_type[nr][nc]][(opposite - temp_rot[nr][nc] + 4) % 4];
//														if (current_open && neighbour_open && temp_powered[nr][nc] == false) {
//															temp_powered[nr][nc] = true;
//															queue[tail][0] = nr;
//															queue[tail][1] = nc;
//															tail++;
//														}
//													}
//												}
//											}
//											int temp_powered_wires = 0;
//											int temp_powered_batteries = 0;
//											for (int r = 0; r < ROWS; r++) {
//												for (int c = 0; c < COLS; c++) {
//													if (temp_powered[r][c] == true) {
//														if (temp_type[r][c] == 5)
//															temp_powered_batteries++;
//														else if (temp_type[r][c] != 4 && temp_type[r][c] != 5)
//															temp_powered_wires++;
//													}
//												}
//											}
//											int new_wires = temp_powered_wires;
//											int new_batteries = temp_powered_batteries;
//											if (new_batteries > 0) {
//												best_row = r;
//												best_col = c;
//												best_action = 1;
//												found_circuit = true;
//											}
//											else if (new_wires > best_wires) {
//												best_wires = new_wires;
//												best_row = r;
//												best_col = c;
//												best_action = 1;
//											}
//										}
//										if (found_circuit == false && r + 1 < 8 && type[r][c] != 4 && type[r][c] != 5 && type[r][c] != type[r + 1][c] && rot[r][c] != rot[r + 1][c]) {
//											for (int i = 0; i < ROWS; i++) {
//												for (int j = 0; j < COLS; j++) {
//													temp_type[i][j] = type[i][j];
//													temp_rot[i][j] = rot[i][j];
//													temp_powered[i][j] = powered[i][j];
//												}
//											}
//											int swapRot = temp_rot[r][c];
//											temp_rot[r][c] = temp_rot[r + 1][c];
//											temp_rot[r + 1][c] = swapRot;
//											int swapType = temp_type[r][c];
//											temp_type[r][c] = temp_type[r + 1][c];
//											temp_type[r + 1][c] = swapType;
//											bool source_found = false;
//											int source_row, source_col;
//											for (int r = 0; r < 8; r++) {
//												for (int c = 0; c < 8; c++) {
//													temp_powered[r][c] = false;
//													if (temp_type[r][c] == 4) {
//														source_row = r;
//														source_col = c;
//														source_found = true;
//														temp_powered[source_row][source_col] = true;
//													}
//												}
//											}
//											int queue[CELLS][2];
//											int head = 0, tail = 0;
//											queue[tail][0] = source_row;
//											queue[tail][1] = source_col;
//											tail++;
//											while (head < tail) {
//												int r = queue[head][0];
//												int c = queue[head][1];
//												head++;
//												for (int d = 0; d < 4; d++) {
//													int nr = r + ROW_STEP[d];
//													int nc = c + COL_STEP[d];
//													if (nr >= 0 && nr < 8 && nc >= 0 && nc < 8) {
//														int opposite = (d + 2) % 4;
//														bool current_open = BASE_OPEN[temp_type[r][c]][(d - temp_rot[r][c] + 4) % 4];
//														bool neighbour_open = BASE_OPEN[temp_type[nr][nc]][(opposite - temp_rot[nr][nc] + 4) % 4];
//														if (current_open && neighbour_open && temp_powered[nr][nc] == false) {
//															temp_powered[nr][nc] = true;
//															queue[tail][0] = nr;
//															queue[tail][1] = nc;
//															tail++;
//														}
//													}
//												}
//											}
//											int temp_powered_wires = 0;
//											int temp_powered_batteries = 0;
//											for (int r = 0; r < ROWS; r++) {
//												for (int c = 0; c < COLS; c++) {
//													if (temp_powered[r][c] == true) {
//														if (temp_type[r][c] == 5)
//															temp_powered_batteries++;
//														else if (temp_type[r][c] != 4 && temp_type[r][c] != 5)
//															temp_powered_wires++;
//													}
//												}
//											}
//											int new_wires = temp_powered_wires;
//											int new_batteries = temp_powered_batteries;
//											if (new_batteries > 0) {
//												best_row = r;
//												best_col = c;
//												best_action = 2;
//												found_circuit = true;
//											}
//											else if (new_wires > best_wires) {
//												best_wires = new_wires;
//												best_row = r;
//												best_col = c;
//												best_action = 2;
//											}
//										}
//									}
//								}
//								if (best_action == -1)
//									cout << "  No single move helps to grow or complete a circuit." << endl;
//								else {
//									cout << "  Hint: ";
//									if (best_action == 0)
//										cout << "R " << best_row + 1 << " " << best_col + 1;
//									else if (best_action == 1)
//										cout << "S " << best_row + 1 << " " << best_col + 1 << " R";
//									else if (best_action == 2)
//										cout << "S " << best_row + 1 << " " << best_col + 1 << " D";
//									if (found_circuit == true)
//										cout << "  completes a circuit." << endl;
//									else
//										cout << "  grows the powered network to " << best_wires << " tiles." << endl;
//								}
//							}
//						}
//						// 4. HELP
//						else if (strcmp(words[0], "HELP") == 0) {
//							if (w_count != 1) {
//								cout << "  Usage: HELP.\n";
//							}
//							else {
//								cout << "  Commands:| R row col | S row col U/D/L/R | H | HELP | Q\n" << endl;
//							}
//						}
//						// 5. QUIT
//						else if (strcmp(words[0], "Q") == 0 || strcmp(words[0], "QUIT") == 0) {
//							if (w_count != 1) {
//								cout << "  Usage: HELP.\n";
//							}
//							else {
//								char ans;
//								cout << "  Quit this level? (Your high scores will not be saved) (Y/N): ";
//								cin >> ans;
//								cin.ignore(10000, '\n');
//								if (ans == 'Y' || ans == 'y') {
//									quit_level = true;
//								}
//								else {
//									cmd[0] = '\0';
//									cout << "  Continue playing.\n";
//								}
//							}
//						}
//						else {
//							cout << "Unknown command. Type HELP for a list.\n";
//						}
//						// Scoring
//						if (accepted_move == true) {
//							int stage = 0;
//							int points = 0;
//							bool powered[ROWS][COLS];
//							bool source_found = false;
//							int source_row, source_col;
//							for (int r = 0; r < 8; r++) {
//								for (int c = 0; c < 8; c++) {
//									powered[r][c] = false;
//									if (arr[r][c] == 'S') {
//										source_row = r;
//										source_col = c;
//										source_found = true;
//										powered[source_row][source_col] = true;
//									}
//								}
//							}
//							int queue[CELLS][2];
//							int head = 0, tail = 0;
//							queue[tail][0] = source_row;
//							queue[tail][1] = source_col;
//							tail++;
//							while (head < tail) {
//								int r = queue[head][0];
//								int c = queue[head][1];
//								head++;
//								for (int d = 0; d < 4; d++) {
//									int nr = r + ROW_STEP[d];
//									int nc = c + COL_STEP[d];
//									if (nr >= 0 && nr < 8 && nc >= 0 && nc < 8) {
//										int opposite = (d + 2) % 4;
//										bool current_open = BASE_OPEN[type[r][c]][(d - rot[r][c] + 4) % 4];
//										bool neighbour_open = BASE_OPEN[type[nr][nc]][(opposite - rot[nr][nc] + 4) % 4];
//										if (current_open && neighbour_open && powered[nr][nc] == false) {
//											powered[nr][nc] = true;
//											queue[tail][0] = nr;
//											queue[tail][1] = nc;
//											tail++;
//										}
//									}
//								}
//							}
//							int powered_wires = 0, powered_batteries = 0;
//							for (int r = 0; r < ROWS; r++) {
//								for (int c = 0; c < COLS; c++) {
//									if (powered[r][c] == true) {
//										if (arr[r][c] == 'B')
//											powered_batteries++;
//										else if (arr[r][c] != 'S' && arr[r][c] != 'B')
//											powered_wires++;
//									}
//								}
//							}
//							// Cascade system
//							while (powered_batteries > 0 && stage < MAX_STAGES) {
//								stage++;
//								int multiplier = stage;
//								if (stage >= MAX_MULTIPLIER)
//									multiplier = MAX_MULTIPLIER;
//								points = powered_wires * POINTS_PER_TILE * multiplier + powered_batteries * POINTS_BATTERY;
//								score += points;
//								if (points > best_stage)
//									best_stage = points;
//								if (stage == 1) {
//									cout << "\n \033[32mCircuit ! Stage " << stage << ": " << powered_wires << " tiles x 10 x " << multiplier << " + " << powered_batteries << " battery x 100 = " << points << " points.\033[0m" << endl;
//								}
//								else if (stage >= 2) {
//									cout << "\n\033[31m Cascade ! Stage " << stage << ": " << powered_wires << " tiles x 10 x " << multiplier << " + " << powered_batteries << " battery x 100 = " << points << " points.\033[0m" << endl;
//								}
//								for (int i = 0; i < ROWS; i++) {
//									for (int j = 0; j < COLS; j++) {
//										if (powered[i][j] == true && arr[i][j] != 'S' && arr[i][j] != 'B') {
//											// random tile pick
//											int pick = rand() % 100;
//											if (pick < 30)
//												arr[i][j] = 'I';
//											else if (pick < 65)
//												arr[i][j] = 'L';
//											else if (pick < 90)
//												arr[i][j] = 'T';
//											else
//												arr[i][j] = 'X';
//											// changing type of that random tile
//											if (arr[i][j] == 'I')
//												type[i][j] = 0;
//											else if (arr[i][j] == 'L')
//												type[i][j] = 1;
//											else if (arr[i][j] == 'T')
//												type[i][j] = 2;
//											else if (arr[i][j] == 'X')
//												type[i][j] = 3;
//											else if (arr[i][j] == 'S')
//												type[i][j] = 4;
//											else if (arr[i][j] == 'B')
//												type[i][j] = 5;
//											//changing rotation of that random tile.
//											if (arr[i][j] == 'X')
//												rot[i][j] = 0;
//											else
//												rot[i][j] = rand() % 4;
//										}
//									}
//								}
//								powered_batteries = 0; powered_wires = 0;
//								// check powered network again
//								bool powered[ROWS][COLS];
//								bool source_found = false;
//								int source_row, source_col;
//								for (int r = 0; r < 8; r++) {
//									for (int c = 0; c < 8; c++) {
//										powered[r][c] = false;
//										if (arr[r][c] == 'S') {
//											source_row = r;
//											source_col = c;
//											source_found = true;
//											powered[source_row][source_col] = true;
//										}
//									}
//								}
//								int queue[CELLS][2];
//								int head = 0, tail = 0;
//								queue[tail][0] = source_row;
//								queue[tail][1] = source_col;
//								tail++;
//								while (head < tail) {
//									int r = queue[head][0];
//									int c = queue[head][1];
//									head++;
//									for (int d = 0; d < 4; d++) {
//										int nr = r + ROW_STEP[d];
//										int nc = c + COL_STEP[d];
//										if (nr >= 0 && nr < 8 && nc >= 0 && nc < 8) {
//											int opposite = (d + 2) % 4;
//											bool current_open = BASE_OPEN[type[r][c]][(d - rot[r][c] + 4) % 4];
//											bool neighbour_open = BASE_OPEN[type[nr][nc]][(opposite - rot[nr][nc] + 4) % 4];
//											if (current_open && neighbour_open && powered[nr][nc] == false) {
//												powered[nr][nc] = true;
//												queue[tail][0] = nr;
//												queue[tail][1] = nc;
//												tail++;
//											}
//										}
//									}
//								}
//								int powered_wires = 0, powered_batteries = 0;
//								for (int r = 0; r < ROWS; r++) {
//									for (int c = 0; c < COLS; c++) {
//										if (powered[r][c] == true) {
//											if (arr[r][c] == 'B')
//												powered_batteries++;
//											else if (arr[r][c] != 'S' && arr[r][c] != 'B')
//												powered_wires++;
//										}
//									}
//								}
//							}
//
//							// Level winning and losing
//
//							if (stage == 0)
//								cout << " No Circuit yet" << endl;
//							if (stage >= 2)
//								cascades += 1;
//							if (score >= LEVEL_TARGET[level_number - 1]) {
//								int original_score = score;
//								int bonus = moves_left * 10;
//								score += bonus;
//								level_complete = true;
//								cout << " \033[32m *** LEVEL COMPLETE ! ***\033[0m" << endl;
//								cout << "  Score " << original_score << " + bonus " << bonus << " (" << moves_left << " moves_left x 10) = " << score << endl;
//								cout << "  Moves used = " << 25 - moves_left << "    Best stage: " << best_stage << " points " << "     Cascades = " << cascades << endl;
//								int pos = 0;
//								while (pos < high_count && high_scores[pos] >= score) {
//									pos++;
//								}
//								if (pos < MAX_SCORES) {
//									if (high_count < MAX_SCORES) {
//										high_count++;
//									}
//									for (int i = high_count - 1; i > pos; i--) {
//										strcpy_s(high_names[i], high_names[i - 1]);
//										high_scores[i] = high_scores[i - 1];
//										high_levels[i] = high_levels[i - 1];
//									}
//									strcpy_s(high_names[pos], name);
//									high_scores[pos] = score;
//									high_levels[pos] = level_number;
//									cout << "\n Your score is in the high score table." << endl;
//								}
//							}
//							else if (moves_left == 0) {
//								cout << " \033[31m *** OUT OF MOVES ***\033[0m" << endl;
//								cout << "  Final score : " << score << "   (Target was " << LEVEL_TARGET[level_number - 1] << ")" << endl;
//								cout << "  Best stage: " << best_stage << "  points      Cascades: " << cascades << endl;
//								level_complete = true;
//							}
//						}
//					}
//				}
//				if (cmd == "Q" || level_complete == true)
//					break;
//			}
//		}
//		cout << " Main Menu : " << endl;
//		cout << "  1  Play a level\n  2  How to play\n  3  High scores\n  0  Exit" << endl;
//		bool is_valid_choice = false;
//		while (is_valid_choice == false)
//		{
//			cout << " Choice: ";
//			cin.getline(choice, 200);
//			int length = strlen(choice);
//			int index = 0;
//			choice_number = 0;
//			bool has_digit = false;
//			while (choice[index] == ' ') {
//				index++;
//			}
//			while (choice[index] >= '0' && choice[index] <= '9') {
//				choice_number = choice_number * 10 + (choice[index] - '0');
//				has_digit = true;
//				index++;
//			}
//			while (choice[index] == ' ') {
//				index++;
//			}
//			if (has_digit == false || choice[index] != '\0') {
//				cout << "   Please type a number." << endl;
//			}
//			else if (choice_number < 0 || choice_number > 3) {
//				cout << "   Please enter a choice only a number from 0 to 3." << endl;
//			}
//			else {
//				is_valid_choice = true;
//			}
//		}
//	}
//	system("pause>0");
//	return 0;
//}