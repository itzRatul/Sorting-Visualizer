#include <stdio.h>
#include <math.h>
#include <conio.h>
#include <windows.h>

#define MAX_ELEMENTS 20
#define MAX_HEIGHT 15

int delay_ms = 400;

// Function to hide console cursor
void hide_cursor() {
    printf("\x1b[?25l");
}

// Function to show console cursor
void show_cursor() {
    printf("\x1b[?25h");
}

// Function to move cursor to X, Y
void gotoxy(int x, int y) {
    printf("\x1b[%d;%dH", y, x);
}

// Function to clear screen
void clear_screen() {
    printf("\x1b[2J\x1b[H"); 
}

// Enable ANSI Escape Codes for Windows 10/11
void setup_console() {
    HANDLE hOut = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD dwMode = 0;
    GetConsoleMode(hOut, &dwMode);
    dwMode |= 0x0004; // ENABLE_VIRTUAL_TERMINAL_PROCESSING
    SetConsoleMode(hOut, dwMode);
    SetConsoleOutputCP(CP_UTF8);
}

// Function to handle '+' and '-' during sorting
void check_speed_control() {
    if (_kbhit()) {
        char ch = _getch();
        if (ch == '+' || ch == '=') {
            delay_ms -= 50;
            if (delay_ms < 10) delay_ms = 10;
        } else if (ch == '-') {
            delay_ms += 50;
            if (delay_ms > 1000) delay_ms = 1000;
        }
    }
}

// Prints the array as a Bar Chart
void print_array(float arr[], int n, int selected1, int selected2) {
    gotoxy(1, 1);
    
    // Find absolute maximum to scale bars correctly (handles negatives too)
    float max_val = (float)fabs(arr[0]);
    for (int i = 1; i < n; i++) {
        float absVal = (float)fabs(arr[i]);
        if (absVal > max_val) max_val = absVal;
    }
    if (max_val == 0) max_val = 1;

    printf("\n\n");
    // Draw the bars
    for (int i = MAX_HEIGHT; i > 0; i--) {
        for (int j = 0; j < n; j++) {
            int current_height = (int)((float)fabs(arr[j]) / max_val * MAX_HEIGHT);
            
            // Ensure minimum height of 1 for very small non-zero numbers
            if (current_height == 0 && arr[j] != 0) {
                current_height = 1;
            }
            
            if (current_height >= i) {
                if (j == selected1 || j == selected2) {
                    printf("\x1b[31m██ \x1b[0m"); // Red for current comparing elements
                } else {
                    printf("\x1b[32m██ \x1b[0m"); // Green for others
                }
            } else {
                printf("   "); // Clear previous lines smoothly
            }
        }
        printf("\x1b[K\n"); // Clear rest of the line to avoid artifacts
    }
    
    // Print baseline
    for (int j = 0; j < n; j++) {
        printf("---");
    }
    printf("\n");
    
    // Print numbers below the bars
    for (int j = 0; j < n; j++) {
        printf("%2.0f ", arr[j]);
    }
    printf("\n\n");
    printf("\x1b[36m============================================================\n");
    printf("Speed Control: [+] Faster | [-] Slower\n");
    printf("Current Delay: %04d ms   \n", delay_ms);
    printf("============================================================\x1b[0m\n");
}

// Swap function
void swap(float *a, float *b) {
    float temp = *a;
    *a = *b;
    *b = temp;
}

// Bubble Sort logic
void bubble_sort(float arr[], int n) {
    clear_screen();
    for (int i = 0; i < n - 1; i++) {
        for (int j = 0; j < n - i - 1; j++) {
            check_speed_control();
            print_array(arr, n, j, j + 1);
            Sleep(delay_ms);
            
            if (arr[j] > arr[j + 1]) {
                swap(&arr[j], &arr[j + 1]);
                print_array(arr, n, j, j + 1);
                Sleep(delay_ms);
            }
        }
    }
    print_array(arr, n, -1, -1);
}

// Selection Sort logic
void selection_sort(float arr[], int n) {
    clear_screen();
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++) {
            check_speed_control();
            print_array(arr, n, min_idx, j);
            Sleep(delay_ms);
            
            if (arr[j] < arr[min_idx]) {
                min_idx = j;
            }
        }
        if (min_idx != i) {
            swap(&arr[min_idx], &arr[i]);
            print_array(arr, n, i, min_idx);
            Sleep(delay_ms);
        }
    }
    print_array(arr, n, -1, -1);
}

// Insertion Sort logic
void insertion_sort(float arr[], int n) {
    clear_screen();
    for (int i = 1; i < n; i++) {
        float key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            check_speed_control();
            arr[j + 1] = arr[j];
            print_array(arr, n, j, j + 1);
            Sleep(delay_ms);
            j--;
        }
        arr[j + 1] = key;
        print_array(arr, n, j + 1, -1);
        Sleep(delay_ms);
    }
    print_array(arr, n, -1, -1);
}

// Merge function for visualization
void merge(float arr[], int n, int l, int m, int r) {
    int i, j, k;
    int n1 = m - l + 1;
    int n2 = r - m;

    float L[MAX_ELEMENTS], R[MAX_ELEMENTS];
    for (i = 0; i < n1; i++)
        L[i] = arr[l + i];
    for (j = 0; j < n2; j++)
        R[j] = arr[m + 1 + j];

    i = 0; j = 0; k = l;
    while (i < n1 && j < n2) {
        check_speed_control();
        print_array(arr, n, l + i, m + 1 + j); // show comparing
        Sleep(delay_ms);
        
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
        }
        print_array(arr, n, k, -1); // show placed
        Sleep(delay_ms);
        k++;
    }

    while (i < n1) {
        check_speed_control();
        arr[k] = L[i];
        print_array(arr, n, k, -1);
        Sleep(delay_ms);
        i++;
        k++;
    }
    while (j < n2) {
        check_speed_control();
        arr[k] = R[j];
        print_array(arr, n, k, -1);
        Sleep(delay_ms);
        j++;
        k++;
    }
}

// Merge sort recursive helper
void merge_sort_helper(float arr[], int n, int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2;
        merge_sort_helper(arr, n, l, m);
        merge_sort_helper(arr, n, m + 1, r);
        merge(arr, n, l, m, r);
    }
}

// Merge Sort main function
void merge_sort_main(float arr[], int n) {
    clear_screen();
    merge_sort_helper(arr, n, 0, n - 1);
    print_array(arr, n, -1, -1);
}

int main() {
    setup_console();
    
    while (1) {
        clear_screen();
        printf("\n\x1b[36m=== Sorting Visualizer ===\x1b[0m\n\n");
        
        int n;
        printf("Enter the number of elements (Example: 10): ");
        if (scanf("%d", &n) != 1) {
            // Clear bad input from buffer before retrying
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF);
            printf("\x1b[31mInvalid input! Please enter a number.\x1b[0m\n");
            Sleep(1500);
            continue;
        }
        // Clear newline left in buffer after scanf
        int ch;
        while ((ch = getchar()) != '\n' && ch != EOF);
        if (n <= 0 || n > MAX_ELEMENTS) {
            printf("\x1b[31mPlease enter a number between 1 and %d.\x1b[0m\n", MAX_ELEMENTS);
            Sleep(1500);
            continue;
        }
        
        float arr[MAX_ELEMENTS];
        printf("\nEnter %d numbers (separated by space):\n", n);
        for (int i = 0; i < n; i++) {
            if (scanf("%f", &arr[i]) != 1) {
                arr[i] = 0;
                getchar(); // remove single bad char to allow parsing rest
            }
        }
        
        int choice;
        printf("\nSelect Sorting Algorithm:\n");
        printf("1. Bubble Sort\n");
        printf("2. Selection Sort\n");
        printf("3. Insertion Sort\n");
        printf("4. Merge Sort\n");
        printf("Your Choice (1-4): ");
        if (scanf("%d", &choice) != 1) {
            choice = 1;
            while (getchar() != '\n');
        }
        
        hide_cursor();
        clear_screen();
        
        switch (choice) {
            case 1:
                bubble_sort(arr, n);
                break;
            case 2:
                selection_sort(arr, n);
                break;
            case 3:
                insertion_sort(arr, n);
                break;
            case 4:
                merge_sort_main(arr, n);
                break;
            default:
                printf("\nInvalid Choice! Defaulting to Bubble Sort...\n");
                Sleep(1000);
                bubble_sort(arr, n);
                break;
        }
        
        show_cursor();
        printf("\n\x1b[32mSorting Completed Successfully!\x1b[0m\n");
        printf("\nDo you want to visualize another array? (y/n): ");
        char again;
        scanf(" %c", &again);
        if (again == 'n' || again == 'N') {
            break;
        }
    }
    
    clear_screen();
    printf("Thank you for using Sorting Visualizer!\n");
    return 0;
}
