/*
 * Assignment 03 - Password Validation (String Handling in C)
 *
 * Build:  gcc -Wall -Wextra -o password_check password_check.c
 * Run:    ./password_check
 *
 * Scoring (max 9):
 *   Length >= 8 ............................ 1 point (if < 8 -> rank 0 immediately)
 *   At least 1 uppercase letter ............ 2 points
 *   At least 3 lowercase letters ........... 2 points
 *   At least 1 symbol ...................... 2 points
 *   At least 3 digits, none sequential ..... 2 points
 *
 * "Sequential" means three digits in a row that go up or down by 1
 * (e.g. 123, 456, 987, 321). Digits like 1, 3, 5 or 135 are fine.
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <termios.h>
#include <unistd.h>

#define MAX_LEN 128

/* Returns 1 if the password contains a run of 3 sequential digits. */
static int has_sequential_digits(const char *p)
{
    size_t n = strlen(p);
    for (size_t i = 0; i + 2 < n; i++) {
        if (isdigit((unsigned char)p[i]) &&
            isdigit((unsigned char)p[i + 1]) &&
            isdigit((unsigned char)p[i + 2])) {
            int d1 = p[i + 1] - p[i];
            int d2 = p[i + 2] - p[i + 1];
            if ((d1 == 1 && d2 == 1) || (d1 == -1 && d2 == -1))
                return 1;
        }
    }
    return 0;
}

int check_password(char *password)
{
    int upper = 0, lower = 0, digits = 0, symbols = 0;
    int score = 0;

    /* Condition 1: minimum length of 8, else weakest (0) */
    if (strlen(password) < 8)
        return 0;
    score += 1;

    for (size_t i = 0; password[i] != '\0'; i++) {
        unsigned char c = (unsigned char)password[i];
        if (isupper(c))       upper++;
        else if (islower(c))  lower++;
        else if (isdigit(c))  digits++;
        else if (ispunct(c))  symbols++;
    }

    if (upper >= 1)   score += 2;   /* Condition 2 */
    if (lower >= 3)   score += 2;   /* Condition 3 */
    if (symbols >= 1) score += 2;   /* Condition 4 */
    if (digits >= 3 && !has_sequential_digits(password))
        score += 2;                 /* Condition 5 */

    return score;
}

/* Bonus: read a line without echoing it (like the SSH prompt). */
static int read_hidden(char *buf, size_t size)
{
    struct termios oldt, newt;
    int is_tty = isatty(STDIN_FILENO);

    if (is_tty) {
        if (tcgetattr(STDIN_FILENO, &oldt) != 0)
            return -1;
        newt = oldt;
        newt.c_lflag &= ~(tcflag_t)ECHO;
        if (tcsetattr(STDIN_FILENO, TCSAFLUSH, &newt) != 0)
            return -1;
    }

    char *res = fgets(buf, (int)size, stdin);

    if (is_tty) {
        tcsetattr(STDIN_FILENO, TCSAFLUSH, &oldt);  /* restore echo */
        putchar('\n');
    }

    if (res == NULL)
        return -1;
    buf[strcspn(buf, "\n")] = '\0';
    return 0;
}

int main(void)
{
    char password[MAX_LEN];

    printf("Enter password: ");
    fflush(stdout);
    if (read_hidden(password, sizeof password) != 0) {
        fprintf(stderr, "Could not read password.\n");
        return 1;
    }

    int rank = check_password(password);
    const char *msg;

    if (rank == 0)       msg = "Weakest - far too short or missing everything!";
    else if (rank <= 2)  msg = "Very weak - easy to guess.";
    else if (rank <= 4)  msg = "Weak - add more variety.";
    else if (rank <= 6)  msg = "Average - getting there.";
    else if (rank <= 8)  msg = "Strong - almost perfect.";
    else                 msg = "Strongest - excellent password!";

    printf("Rank: %d/9 -> %s\n", rank, msg);
    return 0;
}
