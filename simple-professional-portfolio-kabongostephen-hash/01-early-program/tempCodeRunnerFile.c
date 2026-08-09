#include <stdio.h>

void display_menu() {
    printf("\n--- Bit Control Panel (int) ---\n");
    printf("S - Set Bit\nR - Reset Bit\nF - Flip Bit\nD - Display Value\nI - Input New Hex\nQ - Quit\n");
    printf("Choose an option: ");
}

int main() {
    unsigned int value = 0x00;
    char cmd;
    int bit;

    printf("Initial setup. Enter starting hex value: ");
    if (scanf("%x", &value) != 1) value = 0x0;

    while (1) {
        display_menu();
        // The leading space in " %c" skips any whitespace/newlines
        scanf(" %c", &cmd);

        if (cmd == 'Q' || cmd == 'q') {
            printf("Exiting Control Panel.\n");
            break;
        }

        switch (cmd) {
            case 'S': case 's':
                printf("Enter bit position to set (0-31): ");
                scanf("%d", &bit);
                if(bit >= 0 && bit < 32) value |= (1U << bit);
                printf("Value updated.\n");
                break;
            case 'R': case 'r':
                printf("Enter bit position to reset (0-31): ");
                scanf("%d", &bit);
                if(bit >= 0 && bit < 32) value &= ~(1U << bit);
                printf("Value updated.\n");
                break;
            case 'F': case 'f':
                printf("Enter bit position to flip (0-31): ");
                scanf("%d", &bit);
                if(bit >= 0 && bit < 32) value ^= (1U << bit);
                printf("Value updated.\n");
                break;
            case 'D': case 'd':
                printf("Current Value (Hex): 0x%08X\n", value);
                break;
            case 'I': case 'i':
                printf("Enter new hex value: ");
                scanf("%x", &value);
                break;
            default:
                printf("Unknown command!\n");
        }

    }
    return 0;
}