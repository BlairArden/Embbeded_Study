#include "workflow.h"

int main() {
    int choice;
    do {
        choice = banner();
        switch (choice) {
            case 1:
                presentation_contest();
                break;
            case 2:
                read_contest_result();
                break;
            case 3:
                clear_contest_result();
                break;
        }
    } while (choice != 0);

    return 0;
}
