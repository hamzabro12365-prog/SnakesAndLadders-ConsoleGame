#include <iostream>
#include <windows.h>
#include <conio.h>
#include <ctime>
#include <fstream>
using namespace std;


void getRowColbyLeftClick(int& rpos, int& cpos)
{
    HANDLE hInput = GetStdHandle(STD_INPUT_HANDLE);
    DWORD Events;
    INPUT_RECORD InputRecord;
    SetConsoleMode(hInput, ENABLE_PROCESSED_INPUT | ENABLE_MOUSE_INPUT |
        ENABLE_EXTENDED_FLAGS);
    do
    {
        ReadConsoleInput(hInput, &InputRecord, 1, &Events);
        if (InputRecord.Event.MouseEvent.dwButtonState ==

            FROM_LEFT_1ST_BUTTON_PRESSED)

        {
            cpos = InputRecord.Event.MouseEvent.dwMousePosition.X;
            rpos = InputRecord.Event.MouseEvent.dwMousePosition.Y;
            break;
        }
    } while (true);
}



void gotoRowCol(int rpos, int cpos)
{
    COORD scrn;
    HANDLE hOutput = GetStdHandle(STD_OUTPUT_HANDLE);
    scrn.X = cpos;
    scrn.Y = rpos;
    SetConsoleCursorPosition(hOutput, scrn);
}

void color(int k)
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    SetConsoleTextAttribute(hConsole, k);
}

void hideConsoleCursor()
{
    HANDLE hConsole = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO cursorInfo;
    GetConsoleCursorInfo(hConsole, &cursorInfo);
    cursorInfo.bVisible = false;
    SetConsoleCursorInfo(hConsole, &cursorInfo);
}

const int capacity = 100;


void drawline(int p1r, int p1c, int p2r, int p2c, double alpha = 0.01, char sym = -37) {
    for (double t = 0; t <= 1; t += alpha) {
        int pr = ceil(p1r * (1 - t) + p2r * t);
        if (p1r == p2r)
            pr = p1r;
        int pc = ceil(p1c * (1 - t) + p2c * t);
        if (p1c == p2c)
            pc = p1c;
        if (pr < 1 or pr > 90 or pc < 1 or pc > 120)
            continue;
        gotoRowCol(pr, pc);
        cout << sym;
    }
}

void savegame(int nop, int nol, int nos, int count, int wincount, int score[], int ls[], int le[], int ss[], int se[], int rows, int cols, string pnumber[]) {
    ofstream fout("sandl.txt");

    fout << nop << endl;
    fout << nol << endl;
    fout << nos << endl;
    fout << count << endl;
    fout << wincount << endl;
    for (int t = 0; t < nop; t++) {
        fout << score[t] << " ";
    }
    fout << endl;
    for (int t = 0; t < nop; t++) {
        fout << pnumber[t] << " ";
    }
    fout << endl;
    for (int t = 0; t < nol; t++) {
        fout << ls[t] << " ";
    }
    fout << endl;
    for (int t = 0; t < nol; t++) {
        fout << le[t] << " ";
    }
    fout << endl;
    for (int t = 0; t < nos; t++) {
        fout << ss[t] << " ";
    }
    fout << endl;
    for (int t = 0; t < nos; t++) {
        fout << se[t] << " ";
    }
    fout << endl;
}

void loadinto(int& nop, int& nol, int& nos, int& count, int& wincount, int score[], int ls[], int le[], int ss[], int se[], int rows, int cols, string pnumber[]) {
    ifstream rdr("sandl.txt");
    rdr >> nop;
    rdr >> nol;
    rdr >> nos;
    rdr >> count;
    rdr >> wincount;
    for (int i = 0; i < nop; i++) {
        rdr >> score[i];
    }
    for (int i = 0; i < nop; i++) {
        rdr >> pnumber[i];
    }
    for (int i = 0; i < nol; i++) {
        rdr >> ls[i];
    }
    for (int i = 0; i < nol; i++) {
        rdr >> le[i];
    }
    for (int i = 0; i < nos; i++) {
        rdr >> ss[i];
    }
    for (int i = 0; i < nos; i++) {
        rdr >> se[i];
    }
}



void loadgame(int& nop, int& nol, int& nos, int score[], int ls[], int le[], int ss[], int se[], string pnumber[]) {
    system("cls");
    gotoRowCol(0, 0);
    color(15);
    do {
        cout << "ENTER NUMBER OF PLAYERS (2-5): ";
        cin >> nop;
    } while (nop < 2 or nop > 5);
    do {
        cout << "ENTER NUMBER OF LADDERS (2-5): ";
        cin >> nol;
    } while (nol < 2 or nol > 5);

    do {
        cout << "ENTER NUMBER OF SNAKES (2-5): ";
        cin >> nos;
    } while (nos < 2 or nos > 5);
    for (int i = 0; i < nop; i++) {
        score[i] = 0;
    }
    for (int i = 0; i < nop; i++) {
        cout << "ENTER PLAYER " << i + 1 << "s NAME: ";
        cin >> pnumber[i];
    }

    ls[0] = 63; le[0] = 79;
    ls[1] = 9; le[1] = 31;
    ls[2] = 20; le[2] = 44;
    ls[3] = 28; le[3] = 84;
    ls[4] = 53; le[4] = 72;

    ss[0] = 17; se[0] = 7;
    ss[1] = 51; se[1] = 35;
    ss[2] = 89; se[2] = 67;
    ss[3] = 64; se[3] = 60;
    ss[4] = 99; se[4] = 78;
    system("cls");
}




void printnum2(int r, int c, int brow, int bcol, int cenr, int cenc, char sym = -37) {
    gotoRowCol(r * brow + brow * 0.6 + cenr, c * bcol + (bcol / 2) + cenc);
    cout << sym;
}


void number2(int& n, int& r, int& c, int brow, int bcol, int cenr, int cenc, char sym = -37) {
    n -= 1;
    r = 10 - 1 - (n / 10);
    if (r % 2 == 1)
        c = n % 10;
    else
        c = 10 - 1 - (n % 10);
    n += 1;
}

void PrintSineWave(int Cr, int Amp, int W, int Rows, int Cols, char sym = -37) {
    color(4);
    drawline(Rows / 2, 0, Rows / 2, Cols - 1, 0.001);
    int cenc = 0;
    color(1);
    float increment = (360.0 * W) / Cols;
    for (float theta = 0; theta < 360 * W; theta += increment) {
        int r = Cr + (-1 * Amp * sin(theta * (3.14 / 180)));
        gotoRowCol(r, cenc);
        cout << sym;
        cenc += 1;
        Sleep(50);
    }

}



void PrintSineWaveBetweenPoints(int r1, int c1, int r2, int c2, int Amp, int W, char sym = -37) {
    color(4);
    float dr = r2 - r1;
    float dc = c2 - c1;
    float length = sqrt(dr * dr + dc * dc);
    if (length == 0) {
        length = 1;
    }
    float perp_r = dc / length;
    float perp_c = -dr / length;
    color(5);
    const float PI = 3.14;
    int numstep = length * 1.5;
    if (numstep < 2)
        numstep = 2;
    for (int i = 0; i <= numstep; i++) {
        float fraction = (float)i / numstep;
        float r_line = r1 + dr * fraction;
        float c_line = c1 + dc * fraction;
        float theta = fraction * 360.0 * W;
        float offset = -1 * Amp * sin(theta * (PI / 180.0));
        int r = (int)round(r_line + offset * perp_r);
        int c = (int)round(c_line + offset * perp_c);
        gotoRowCol(r, c);
        cout << sym;
    }
}




void drawSnakesAndLadders(int nol, int nos, int ls[], int le[], int ss[], int se[], int brow, int bcol, int cenr, int cenc) {
    color(10);
    for (int i = 0; i < nol; i++) {
        int r1, c1, r2, c2;
        number2(ls[i], r1, c1, brow, bcol, cenr, cenc);
        number2(le[i], r2, c2, brow, bcol, cenr, cenc);
        drawline(r1 * brow + brow * 0.6 + cenr, c1 * bcol + (bcol / 2) + cenc, r2 * brow + brow * 0.6 + cenr, c2 * bcol + (bcol / 2) + cenc, 0.01, -37);
        drawline(r1 * brow + brow * 0.6 + cenr, c1 * bcol + (bcol / 2) + cenc + 3, r2 * brow + brow * 0.6 + cenr, c2 * bcol + (bcol / 2) + cenc + 3, 0.01, -37);
    }

    color(12);
    for (int i = 0; i < nos; i++) {
        int r1, c1, r2, c2;
        number2(ss[i], r1, c1, brow, bcol, cenr, cenc);
        number2(se[i], r2, c2, brow, bcol, cenr, cenc);
        PrintSineWaveBetweenPoints(r1 * brow + brow * 0.6 + cenr, c1 * bcol + (bcol / 2) + cenc, r2 * brow + brow * 0.6 + cenr, c2 * bcol + (bcol / 2) + cenc, 2, 2);
    }
}



bool ladder(int ls[], int le[], int nol, int& x) {
    for (int i = 0; i < nol; i++) {
        if (ls[i] == x) {
            x = le[i];
            return true;
        }
    }
    return false;
}

bool snake(int ss[], int se[], int nos, int& x) {
    for (int i = 0; i < nos; i++) {
        if (ss[i] == x) {
            x = se[i];
            return true;
        }
    }
    return false;
}


void updplayer(int& x, int dice) {
    if (x == 0) {
        if (dice == 6) {
            x = 1;
        }
    }
    else {
        if (x + dice > 100) {
        }
        else {
            x += dice;
        }
    }
}

void rectangle2(int cenr, int cenc, int rows, int cols, char sym = -37) {
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            gotoRowCol(r + cenr, c + cenc);
            cout << sym;
        }
    }
}



void showd(int cr, int cc, int d, char sym = -37) {
    if (d == 1) {
        gotoRowCol(cr, cc);
        cout << sym;
        Sleep(100);
        gotoRowCol(cr, cc);
        cout << ' ';
    }
    else
        if (d == 2) {
            gotoRowCol(cr, cc - 2);
            cout << sym;
            gotoRowCol(cr, cc + 2);
            cout << sym;
            Sleep(100);
            gotoRowCol(cr, cc - 2);
            cout << ' ';
            gotoRowCol(cr, cc + 2);
            cout << ' ';
        }
        else
            if (d == 3) {
                gotoRowCol(cr, cc - 2);
                cout << sym;
                gotoRowCol(cr, cc + 2);
                cout << sym;
                gotoRowCol(cr + 2, cc);
                cout << sym;
                Sleep(100);
                gotoRowCol(cr, cc - 2);
                cout << ' ';
                gotoRowCol(cr, cc + 2);
                cout << ' ';
                gotoRowCol(cr + 2, cc);
                cout << ' ';
            }
            else
                if (d == 4) {
                    gotoRowCol(cr - 2, cc - 2);
                    cout << sym;
                    gotoRowCol(cr - 2, cc + 2);
                    cout << sym;
                    gotoRowCol(cr + 2, cc - 2);
                    cout << sym;
                    gotoRowCol(cr + 2, cc + 2);
                    cout << sym;
                    Sleep(100);
                    gotoRowCol(cr - 2, cc - 2);
                    cout << ' ';
                    gotoRowCol(cr - 2, cc + 2);
                    cout << ' ';
                    gotoRowCol(cr + 2, cc - 2);
                    cout << ' ';
                    gotoRowCol(cr + 2, cc + 2);
                    cout << ' ';
                }
                else
                    if (d == 5) {
                        gotoRowCol(cr - 2, cc - 2);
                        cout << sym;
                        gotoRowCol(cr - 2, cc + 2);
                        cout << sym;
                        gotoRowCol(cr, cc);
                        cout << sym;
                        gotoRowCol(cr + 2, cc - 2);
                        cout << sym;
                        gotoRowCol(cr + 2, cc + 2);
                        cout << sym;
                        Sleep(90);
                        gotoRowCol(cr - 2, cc - 2);
                        cout << ' ';
                        gotoRowCol(cr - 2, cc + 2);
                        cout << ' ';
                        gotoRowCol(cr, cc);
                        cout << ' ';
                        gotoRowCol(cr + 2, cc - 2);
                        cout << ' ';
                        gotoRowCol(cr + 2, cc + 2);
                        cout << ' ';
                    }
                    else
                    {
                        gotoRowCol(cr - 2, cc - 2);
                        cout << sym;
                        gotoRowCol(cr - 2, cc + 2);
                        cout << sym;
                        gotoRowCol(cr, cc - 2);
                        cout << sym;
                        gotoRowCol(cr, cc + 2);
                        cout << sym;
                        gotoRowCol(cr + 2, cc - 2);
                        cout << sym;
                        gotoRowCol(cr + 2, cc + 2);
                        cout << sym;
                        Sleep(90);
                        gotoRowCol(cr - 2, cc - 2);
                        cout << ' ';
                        gotoRowCol(cr - 2, cc + 2);
                        cout << ' ';
                        gotoRowCol(cr, cc - 2);
                        cout << ' ';
                        gotoRowCol(cr, cc + 2);
                        cout << ' ';
                        gotoRowCol(cr + 2, cc - 2);
                        cout << ' ';
                        gotoRowCol(cr + 2, cc + 2);
                        cout << ' ';
                    }

}




void showdice(int cr, int cc, int d, char sym = -37) {
    if (d == 1) {
        gotoRowCol(cr, cc);
        cout << sym;
    }
    else
        if (d == 2) {
            gotoRowCol(cr, cc - 2);
            cout << sym;
            gotoRowCol(cr, cc + 2);
            cout << sym;
        }
        else
            if (d == 3) {
                gotoRowCol(cr, cc - 2);
                cout << sym;
                gotoRowCol(cr, cc + 2);
                cout << sym;
                gotoRowCol(cr + 2, cc);
                cout << sym;
            }
            else
                if (d == 4) {
                    gotoRowCol(cr - 2, cc - 2);
                    cout << sym;
                    gotoRowCol(cr - 2, cc + 2);
                    cout << sym;
                    gotoRowCol(cr + 2, cc - 2);
                    cout << sym;
                    gotoRowCol(cr + 2, cc + 2);
                    cout << sym;
                }
                else
                    if (d == 5) {
                        gotoRowCol(cr - 2, cc - 2);
                        cout << sym;
                        gotoRowCol(cr - 2, cc + 2);
                        cout << sym;
                        gotoRowCol(cr, cc);
                        cout << sym;
                        gotoRowCol(cr + 2, cc - 2);
                        cout << sym;
                        gotoRowCol(cr + 2, cc + 2);
                        cout << sym;
                    }
                    else
                    {
                        gotoRowCol(cr - 2, cc - 2);
                        cout << sym;
                        gotoRowCol(cr - 2, cc + 2);
                        cout << sym;
                        gotoRowCol(cr, cc - 2);
                        cout << sym;
                        gotoRowCol(cr, cc + 2);
                        cout << sym;
                        gotoRowCol(cr + 2, cc - 2);
                        cout << sym;
                        gotoRowCol(cr + 2, cc + 2);
                        cout << sym;
                    }

}


int roll(int cenr, int cenc, int brow, int bcol) {
    char k;
    int d;
    int diceRow = (cenr + brow * 4) + brow;
    int diceCol = (cenc + bcol * 10) + (bcol * 3 + 1) / 2;
    for (int r = cenr + brow * 4 + 2; r < cenr + brow * 4 + brow * 2 - 2; r++) {
        for (int c = cenc + bcol * 10 + 2; c < cenc + bcol * 10 + bcol * 1.5 - 1; c++) {
            gotoRowCol(r, c);
            cout << "     ";
        }
    }
    while (true) {
        d = rand() % 6 + 1;
        if (_kbhit()) {
            k = _getch();
            showdice(diceRow, diceCol, d);
            return d;
        }
        else
        {
            showd(diceRow, diceCol, d);
        }
    }
}

void display(int x, int cenr, int cenc, int pcolor[], string pnumber[]) {
    gotoRowCol(cenr + 28, cenc * 12 - 4);
    cout << "                      ";
    color(pcolor[x - 1]);
    gotoRowCol(cenr + 28, cenc * 12 - 4);
    cout << "PLAYER " << pnumber[x - 1] << "'s TURN";
}

void getpos(int n, int& r, int& c, int brow, int bcol, int cenr, int cenc, int p_index) {
    n -= 1;
    int grid_r = 10 - 1 - (n / 10);
    int grid_c;
    if (grid_r % 2 == 1)
        grid_c = n % 10;
    else
        grid_c = 10 - 1 - (n % 10);

    int num_r = grid_r * brow + brow / 3 + cenr;
    int num_c = grid_c * bcol + (bcol / 2) + cenc;

    r = num_r + 1;
    c = num_c + p_index;
}


void game(int nop, int nol, int nos, int score[], int ls[], int le[], int ss[], int se[],
    int brow, int bcol, int cenr, int cenc, int rows, int cols, string pnumber[])
{
    color(5);
    gotoRowCol(cenr + 8, cenc * 12 - 5);
    cout << "PRESS BUTTON FOR ROLL";
    gotoRowCol(cenr + 18, cenc * 12 - 5);
    cout << "PRESS ANY KEY FOR STOP";
    color(9);
    gotoRowCol(cenr - 2, cenc * 12 - 10);
    cout << "PRESS BLUE BUTTON FOR SAVING GAME";
    int turn = 0;
    int winner = -1;
    int oldscore;
    int count = 0;
    int pcolor[5] = { 15, 12, 6, 9,10 };
    char sym = -37;
    int wincount = 0;
    int check = 0;
    int out = 0;

    do {
        int winner = -1;
        do {
            out = 0;
            check = 0;
            display(turn + 1, cenr, cenc, pcolor, pnumber);
            oldscore = score[turn];
            int dice;
            int posr = 0, posc = 0;
            for (int i = 0; i < nop; i++) {
                gotoRowCol(rows / 3 + i, cols * 0.8);
                color(pcolor[i]);
                cout << "                     ";
            }
            for (int i = 0; i < nop; i++) {
                gotoRowCol(rows / 3 - 1 + i, cols * 0.75);
                color(pcolor[i]);
                if (score[i] == 0)
                    cout << pnumber[i] << " (Home)" << " POSITION = " << score[i] << "       ";
                else
                    cout << pnumber[i] << " POSITION = " << score[i] << "          ";
            }
            color(3);
            gotoRowCol(cenr + 60, cenc * 12 - 4);
            cout << "TURN COMPLETED: " << count;
            do {
                getRowColbyLeftClick(posr, posc);
                if (posr > cenr and posr<cenr + rows / 12 and posc >cenc * 12 and posc < cenc * 12 + cols / 15)
                    check = 1;
            } while ((posr <cenr + 10 or posr>cenr + 10 + rows / 12 or posc <cenc * 12 or posc >cenc * 12 + cols / 15) and (posr < cenr or posr>cenr + rows / 12 or posc <cenc * 12 or posc > cenc * 12 + cols / 15));
            if (check == 1) {
                savegame(nop, nol, nos, count, wincount, score, ls, le, ss, se, rows, cols, pnumber);
                system("cls");
                gotoRowCol(rows / 2, cols / 2 - 4);
                cout << "GAME SAVED";
                out = 1;
                break;
            }
            dice = roll(cenr, cenc, brow, bcol);
            gotoRowCol(cenr + 50, cenc * 12 - 4);
            cout << "                             ";
            gotoRowCol(cenr + 50, cenc * 12 - 4);
            color(pcolor[turn]);
            cout << pnumber[turn] << " ROLLED " << dice;
            count += 1;
            color(13);
            gotoRowCol(cenr + 60, cenc * 12 - 4);
            cout << "TURN COMPLETED: " << count;
            if (oldscore == 0) {
            }
            else {
                int r, c;
                getpos(oldscore, r, c, brow, bcol, cenr, cenc, turn);
                gotoRowCol(r, c - 2);
                cout << " ";
            }
            updplayer(score[turn], dice);
            if (ladder(ls, le, nol, score[turn])) {
            }
            else
                if (snake(ss, se, nos, score[turn])) {
                }

            if (score[turn] > 0) {
                int r, c;
                getpos(score[turn], r, c, brow, bcol, cenr, cenc, turn);
                gotoRowCol(r, c - 2);
                color(pcolor[turn]);
                cout << sym;
            }

            if (score[turn] >= 100) {
                winner = turn;
                turn = (turn + 1) % nop;
            }
            else {
                if (dice != 6) {
                    Sleep(1000);
                    turn = (turn + 1) % nop;
                }
            }


        } while (winner == -1);
        if (out == 1)
            break;
        wincount += 1;
        gotoRowCol(rows - 5, 75);
        color(14);
        cout << "--- CONGRATULATIONS! PLAYER " << pnumber[winner] << " WINS! ---";
    } while (wincount != nop);

}






void printnum(int r, int c, int brow, int bcol, int n, int cenr, int cenc) {
    gotoRowCol(r * brow + brow / 3 + cenr, c * bcol + (bcol / 2) + cenc);
    cout << n;
}


void number(int n, int brow, int bcol, int cenr, int cenc) {
    n -= 1;
    int c;
    int r = 10 - 1 - (n / 10);
    if (r % 2 == 1)
        c = n % 10;
    else
        c = 10 - 1 - (n % 10);
    n += 1;
    printnum(r, c, brow, bcol, n, cenr, cenc);
}


void rectangle(int cenr, int cenc, int rows, int cols, char sym = -37) {
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (r == 0 or c == 0) {
                gotoRowCol(r + cenr, c + cenc);
                cout << sym;
            }
        }
    }
}

void rectangle3(int cenr, int cenc, int rows, int cols, char sym = -37) {
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (r == 0 or c == 0 or r == rows - 1 or c == cols - 1) {
                gotoRowCol(r + cenr, c + cenc);
                cout << sym;
            }
        }
    }
}


void dicebox(int cenr, int cenc, int rows, int cols, char sym = -37) {
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            if (r == 0 or r == rows - 1 or c == cols - 1 or c == 0) {
                gotoRowCol(r + cenr, c + cenc);
                cout << sym;
            }
        }
    }
}

void grid(int brow, int bcol, int cenr, int cenc) {
    color(14);
    dicebox(cenr + brow * 4, cenc + bcol * 10 + 1, brow * 2 + 1, bcol * 3 + 1);
    color(5);
    dicebox(cenr + 57, cenc * 12 - 6, brow * 0.85 + 1, bcol * 3 - 3);
    color(8);
    dicebox(cenr + 26, cenc * 12 - 6, brow * 0.85 - 1, bcol * 3.5 - 1);
    color(11);
    for (int r = 0; r < 10; r++) {
        for (int c = 0; c < 10; c++) {
            rectangle(cenr + brow * r, cenc + bcol * c, brow, bcol);
        }
    }
    char sym = -37;
    for (int r = 10 * brow + cenr, c = cenc; c < 10 * bcol + cenc; c++) {
        gotoRowCol(r, c);
        cout << sym;
    }
    for (int r = cenr, c = cenc + bcol * 10; r <= 10 * brow + cenr; r++) {
        gotoRowCol(r, c);
        cout << sym;
    }

    color(4);
    for (int n = 1; n <= 100; n++)
        number(n, brow, bcol, cenr, cenc);
}

void menu(int rows, int cols, int brow, int bcol, int& n) {
    color(2);
    rectangle3(rows / 2 - 4, cols / 7, brow, bcol * 4);
    color(3);
    rectangle3(rows / 2 - 4, cols * 0.50, brow, bcol * 4);
    color(2);
    gotoRowCol(rows / 2, cols / 2 - 40);
    cout << "CLICK HERE FOR NEW GAME";
    color(3);
    gotoRowCol(rows / 2, cols / 2 + 5);
    cout << "CLICK HERE FOR CONTINUE";
    int posr, posc;
    n = 0;
    do {
        getRowColbyLeftClick(posr, posc);
        if (posr > rows / 2 - 4 and posr < rows / 2 - 4 + brow and posc >cols / 7 and posc < cols / 7 + bcol * 4)
            n = 1;
    } while ((posr<rows / 2 - 4 or posr >rows / 2 - 4 + brow or posc <cols / 7 or posc>cols / 7 + bcol * 4) and (posr<rows / 2 - 4 or posr >rows / 2 - 4 + brow or posc <cols * 0.5 or posc>cols * 0.5 + bcol * 4));
    system("cls");
}


int main() {
    hideConsoleCursor();

    int rows = 85, cols = 120;
    int nop, nol, nos;
    int score[capacity], ls[capacity], le[capacity], ss[capacity], se[capacity];
    string pnumber[capacity];
    int brow = rows / 10;
    int bcol = cols / 15;
    int cenr = rows / 12;
    int cenc = cols / 15;
    int n;
    int count, wincount;
    menu(rows, cols, brow, bcol, n);
    if (n == 1)
        loadgame(nop, nol, nos, score, ls, le, ss, se, pnumber);
    else
        loadinto(nop, nol, nos, count, wincount, score, ls, le, ss, se, rows, cols, pnumber);
    grid(brow, bcol, cenr, cenc);
    rectangle2(cenr + 10, cenc * 12, rows / 12, cols / 15);
    color(9);
    rectangle2(cenr, cenc * 12, rows / 12, cols / 15);
    drawSnakesAndLadders(nol, nos, ls, le, ss, se, brow, bcol, cenr, cenc);
    game(nop, nol, nos, score, ls, le, ss, se, brow, bcol, cenr, cenc, rows, cols, pnumber);

    _getch();
    return 0;
}