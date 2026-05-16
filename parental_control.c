/* === PARENTAL CONTROL ===
Суть программы это ограничивать время проведенное за ПК
Просто измените параметры Settings и всё
*/

// === АВТОРЫ ===
// Zarant639
// ==============

// === ЛИЦЕНЗИЯ ===
// GNU GPL v2
// ================

// === SETTINGS =======================
// Настройки родительского контроля
#define ALARM 3600             "alarm"
#define CHILD 1             "child_pid"
#define SECONDS 0          "seconds"
#define PARENTAL_LIMIT_SECONDS 3600
#define PARENTAL_WARNING_MINUTES 5
#define PARENTAL_BLOCK_APPS "steam,game.exe"
// Настройки цветов

// Для чего цвета
#define COLOR WHITE_GREEN
#define COLOR_WARNING BRIGHT_YELLOW
#define COLOR_ALARM BRIGHT_RED
#define COLOR_TIMESTRAMP BRIGHT_CYAN
#define COLOR_RESET RESET

// Не трогать
#define COLOR_WRITE(color, msg) \
    do { safe_write(2, color); safe_write(2, msg); safe_write(2, RESET); } while(0)

// Таблица цветов (раскоментируй и вставь выше)
//#define BLACK   "\033[30m"
//#define RED     "\033[31m"
//#define GREEN   "\033[32m"
//#define YELLOW  "\033[33m"
//#define BLUE    "\033[34m"
//#define MAGENTA "\033[35m"
//#define CYAN    "\033[36m"
//#define WHITE   "\033[37m"

/* ЯРКИЕ ВЕРСИИ */
//#define BRIGHT_BLACK   "\033[90m"
#define BRIGHT_RED     "\033[91m"
//#define BRIGHT_GREEN   "\033[92m"
#define BRIGHT_YELLOW  "\033[93m"
//#define BRIGHT_BLUE    "\033[94m"
//#define BRIGHT_MAGENTA "\033[95m"
#define BRIGHT_CYAN    "\033[96m"
#define BRIGHT_WHITE   "\033[97m"

/* ФОНЫ */
//#define BG_BLACK   "\033[40m"
//#define BG_RED     "\033[41m"
//#define BG_GREEN   "\033[42m"
//#define BG_YELLOW  "\033[43m"
//#define BG_BLUE    "\033[44m"
//#define BG_MAGENTA "\033[45m"
//#define BG_CYAN    "\033[46m"
//#define BG_WHITE   "\033[47m"

#define RESET "\033[0m"
// ====================================

// === LIBRARY ===========
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <sys/wait.h>
#include <signal.h>
// =======================

pid_t child_pid;

void timeout_handler(int sig) {
    (void)sig; // не используем, но GCC/Clang не ругаются
    if (child_pid > 0) {
        write(2, "Timeout! Killing child...\n", 26);
        kill(child_pid, SIGTERM);
    }
}

int main(int argc, char *argv[]) {
    
    //Выделяем память для оптимизации программы
    int *buffer = malloc(1024);
        if (buffer == NULL) {
            perror("malloc");
            return 1;
        }
    
    char **child_argv = malloc(sizeof(char));
        if (child_argv == NULL) {
            perror("malloc");
            return 1;
        }
        
    // Используем для такого порядка алгоритма
        if (argc < 3) {
            write(2, "Usage: timeout <seconds> <program> [args...]\n", 46);
            return 1;
    }

    int seconds = strtol(argv[1], NULL, 10);
        if (seconds <= 0) {
            write(2, "Invalid timeout\n", 16);
            return 1;
    }

    // Настраиваем обработчик сигнала SIGALRM
    struct sigaction sa;
    sa.sa_handler = timeout_handler;
    sigemptyset(&sa.sa_mask);
    sa.sa_flags = 0;
    sigaction(SIGALRM, &sa, NULL);

    child_pid = fork();
        if (child_pid == -1) {
            perror("fork");
            return 1;
    }

        if (child_pid == 0) {
            execvp(argv[2], &argv[2]);
            perror("exec");
            exit(1);
    }

    // Родитель: устанавливаем таймер и ждём
    alarm(seconds);

    int status;
    waitpid(child_pid, &status, 0);

        if (WIFSIGNALED(status)) {
            write(1, "Program was terminated by timeout\n", 35);
            return 1;
    }

    write(1, "Program finished successfully\n", 31);
    
    free(child_argv);
    free(buffer);
    
return 0;
}
