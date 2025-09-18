#include <stdio.h>
#include <stdlib.h>
#include <ctype.h>
#include <string.h>
#include <inttypes.h>           // For PRIxx and SCNxx macros (optional)
#include "stm32f4xx_hal.h"      // for UNUSED() macro
#include "cmd_line_buffer.h"
#include "cmd_parser.h"
#include "pendulum.h"
#include "data_logging.h"

// If heartbeat command is provided by another module:
#include "heartbeat_cmd.h"      // must declare: void heartbeat_cmd(int argc, char *argv[]);

// -----------------------------------------------------------------------------
// Command table entry
// -----------------------------------------------------------------------------
typedef struct
{
    void (*func)(int argc, char *argv[]);   // command function pointer
    const char *cmd;                        // command name
    const char *args;                       // command arguments syntax
    const char *help;                       // command description
} CMD_T;

// -----------------------------------------------------------------------------
// Forward declarations for built-in commands (static linkage)
// -----------------------------------------------------------------------------
static void _help(int, char *[]);
static void _reset(int, char *[]);
static void _cmd_getPotentiometerVoltage(int, char *[]);
static void _cmd_logPot(int, char *[]);
static void _cmd_logIMU(int, char *[]);

// -----------------------------------------------------------------------------
// Command table
// -----------------------------------------------------------------------------
static CMD_T cmd_table[] =
{
    { _help,     "help",     "",               "Displays this help message" },
    { _reset,    "reset",    "",               "Restarts the system." },
    { heartbeat_cmd, "heartbeat", "[start|stop]", "Get status or start/stop heartbeat task" },
    { _cmd_getPotentiometerVoltage, "getPot", "", "Displays the potentiometer voltage level." },
    { _cmd_logPot, "logPot", "",               "Log pot at 200 Hz for 2 s as CSV." },

    // Lab 7 IMU logger: prints (time,accelAngle,gyroVelocity,voltage) @ 200 Hz for 5 s
    { _cmd_logIMU, "logIMU", "",               "Start 5 s IMU logging @200 Hz (time,accelAngle,gyroVelocity,voltage)" },
    { _cmd_logIMU, "imu",    "",               "Alias of logIMU" },
};

enum { CMD_TABLE_SIZE  = sizeof(cmd_table) / sizeof(CMD_T) };
enum { CMD_MAX_TOKENS  = 5 };   // Maximum number of tokens to process (command + arguments)

// -----------------------------------------------------------------------------
// Local helpers
// -----------------------------------------------------------------------------
static void _print_chip_pinout(void);
static int  _makeargv(char *s, char *argv[], int argvsize);

// -----------------------------------------------------------------------------
// Command implementations
// -----------------------------------------------------------------------------
static void _help(int argc, char *argv[])
{
    UNUSED(argv);

    printf("\n\n");
    _print_chip_pinout();
    printf("\n");

    // POSIX.1-2008 style argument help table
    switch (argc)
    {
    case 1:
        printf("   Command  Arguments            Description\n");
        printf("-------------------------------------------\n");
        for (int i = 0; i < CMD_TABLE_SIZE; i++)
        {
            printf("%10s %-20s %s\n", cmd_table[i].cmd, cmd_table[i].args, cmd_table[i].help);
        }
        break;
    case 2:
        printf("Not yet implemented.\n\n");
        // TODO: If needed, scan cmd_table for extended help by name.
        break;
    default:
        printf("help is expecting zero or one argument.\n\n");
    }
}

static void _reset(int argc, char *argv[])
{
    UNUSED(argc);
    UNUSED(argv);
    // Reset the system
    HAL_NVIC_SystemReset();
}

static void _cmd_getPotentiometerVoltage(int argc, char *argv[])
{
    UNUSED(argc);
    UNUSED(argv);

    float v = pendulum_read_voltage();
    printf("Potentiometer: %.6f V\r\n", v);
}

static void _cmd_logPot(int argc, char *argv[])
{
    UNUSED(argc);
    UNUSED(argv);
    pend_logging_start();
}

static void _cmd_logIMU(int argc, char *argv[])
{
    UNUSED(argc);
    UNUSED(argv);
    printf("Starting IMU logging: 5 s @ 200 Hz (time,accelAngle,gyroVelocity,voltage)\r\n");
    imu_logging_start();   // exact lab entry point
}

// -----------------------------------------------------------------------------
// Pretty pinout (unchanged from your version)
// -----------------------------------------------------------------------------
static void _print_chip_pinout(void)
{
    printf(
        "Pin configuration:\n"
        "\n"
        "       .---------------------------------------.\n"
        " PC10--|  1  2 --PC11              PC9--  1  2 |--PC8\n"
        " PC12--|  3  4 --PD2               PB8--  3  4 |--PC6\n"
        "  VDD--|  5  6 --E5V               PB9--  5  6 |--PC5\n"
        "BOOT0--|  7  8 --GND              AVDD--  7  8 |--U5V\n"
        "   NC--|  9 10 --NC                GND--  9 10 |--NC\n"
        "   NC--| 11 12 --IOREF             PA5-- 11 12 |--PA12\n"
        " PA13--| 13 14 --RESET             PA6-- 13 14 |--PA11\n"
        " PA14--| 15 16 --+3v3              PA7-- 15 16 |--PB12\n"
        " PA15--| 17 18 --+5v               PB6-- 17 18 |--NC\n"
        "  GND--| 19 20 --GND               PC7-- 19 20 |--GND\n"
        "  PB7--| 21 22 --GND               PA9-- 21 22 |--PB2\n"
        " PC13--| 23 24 --VIN               PA8-- 23 24 |--PB1\n"
        " PC14--| 25 26 --NC               PB10-- 25 26 |--PB15\n"
        " PC15--| 27 28 --PA0               PB4-- 27 28 |--PB14\n"
        "  PH0--| 29 30 --PA1               PB5-- 29 30 |--PB13\n"
        "  PH1--| 31 32 --PA4               PB3-- 31 32 |--AGND\n"
        " VBAT--| 33 34 --PB0              PA10-- 33 34 |--PC4\n"
        "  PC2--| 35 36 --PC1               PA2-- 35 36 |--NC\n"
        "  PC3--| 37 38 --PC0               PA3-- 37 38 |--NC\n"
        "       |________                   ____________|\n"
        "                \\_________________/\n"
    );
}

// -----------------------------------------------------------------------------
// Parser entry
// -----------------------------------------------------------------------------
#ifdef NO_LD_WRAP
void cmd_parse(char *) __asm__("___real_cmd_parse");
#endif

void cmd_parse(char *cmd)
{
    if (cmd == NULL)
    {
        printf("ERROR: Tried to parse NULL command pointer\n");
        return;
    }

    // Tokenise command string
    char *argv[CMD_MAX_TOKENS];
    int argc = _makeargv(cmd, argv, CMD_MAX_TOKENS);

    // Guard: empty/whitespace-only input => nothing to do
    if (argc == 0)
    {
        return;
    }

    // Execute corresponding command function
    for (int i = 0; i < CMD_TABLE_SIZE; i++)
    {
        if (strcmp(argv[0], cmd_table[i].cmd) == 0)
        {
            cmd_table[i].func(argc, argv);
            return;
        }
    }

    // Command not found
    printf("Unknown command: \"%s\"\n", argv[0]);
}

// -----------------------------------------------------------------------------
// Simple whitespace tokenizer
// -----------------------------------------------------------------------------
static int _makeargv(char *s, char *argv[], int argvsize)
{
    char *p = s;
    int argc = 0;

    for (int i = 0; i < argvsize; ++i)
    {
        // skip leading whitespace
        while (isspace((unsigned char)*p))
            p++;

        if (*p != '\0')
        {
            argv[argc++] = p;
        }
        else
        {
            argv[argc] = NULL;
            break;
        }

        // scan over arg
        while (*p != '\0' && !isspace((unsigned char)*p))
            p++;

        // terminate arg
        if (*p != '\0' && i < argvsize - 1)
            *p++ = '\0';
    }

    return argc;
}
