#include "scanKey.h"

#ifdef _WIN32
    #include <conio.h>

    char leerTecla(void) {
        if (_kbhit()) {
            return _getch();
        }
        return 0;
    }
#else
    #include <termios.h>
    #include <unistd.h>

    char leerTecla(void) {
        struct termios orig, raw;
        char c = 0;

        tcgetattr(STDIN_FILENO, &orig);
        raw = orig;
        raw.c_lflag &= ~(ICANON | ECHO);
        raw.c_cc[VMIN] = 0;
        raw.c_cc[VTIME] = 0;

        tcsetattr(STDIN_FILENO, TCSANOW, &raw);
        read(STDIN_FILENO, &c, 1);
        tcsetattr(STDIN_FILENO, TCSANOW, &orig);

        return c;
    }
#endif
