#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <time.h>

typedef struct Customer {
    int arrival_time;
    int service_time_needed;
    int wait_time;
    struct Customer *next; // pointer
} Customer;

typedef struct BankQueue {
    Customer *front;
    Customer *back;
    int count;
} BankQueue;

//Function declare
void enqueue(BankQueue *q, int minute);
Customer *dequeue(BankQueue *q);
int get_arrivals(double lambda);
void analyze_data(int *arr, int size);
int compare_ints(const void *a, const void *b); // For sorting

//Global Variables
int *wait_times = NULL;
int wait_count = 0;
int wait_capacity = 100;


int teller_free_time = 0;

// main program: 480-Minute Day
int main() {
    srand((unsigned int)time(NULL));
    double lambda;

    printf("Bank Queue Simulator \n");
    printf("Enter avg customers per minute: ");
    if (scanf("%lf", &lambda) != 1 || lambda <= 0) return 1;

    // dynamic array+
    wait_times = (int *)malloc(wait_capacity * sizeof(int));
    if (wait_times == NULL) {
        printf("FATAL ERROR: Malloc failed.\n"); return 1;
    }

    BankQueue line = {NULL, NULL, 0}; // Initializing the queue

    printf("\n Starting 480-Minute day \n");

    // loop for the day
    for (int minute = 0; minute < 480; minute++) {

        // arrivals
        int arrived_count = get_arrivals(lambda);
        for (int i = 0; i < arrived_count; i++) {
            // Add customer to the end of the line
            enqueue(&line, minute);
        }

        // service
        if (minute >= teller_free_time && line.count > 0) {
            
            Customer *served_customer = dequeue(&line);

            // Calculate wait time
            served_customer->wait_time = minute - served_customer->arrival_time;

            if (wait_count >= wait_capacity) {
                wait_capacity *= 2;
                wait_times = (int *)realloc(wait_times, wait_capacity * sizeof(int));
                if (wait_times == NULL) { free(served_customer); return 1; }
            }
            wait_times[wait_count++] = served_customer->wait_time;

            teller_free_time = minute + served_customer->service_time_needed;

            free(served_customer);
        }
    } 

    // final analysis
    if (wait_count > 0) {
        analyze_data(wait_times, wait_count);
    } else {
        printf("\nNo customers were served.\n");
    }

    // free memory
    while (line.front != NULL) {
        free(dequeue(&line));
    }
    free(wait_times);

    return 0;
}

int get_arrivals(double lambda) {
    int arrivals = 0;
    
    // P(k) = (lambda^k * e^(-lambda)) / k!
    double p0 = exp(-lambda); // Probability of 0 arrivals
    double p1 = lambda * p0; // Probability of 1 arrival

    // Get a random number between 0 and 1
    double r = rand() / (double)RAND_MAX;

    if (r < p0) {
        arrivals = 0;
    } else if (r < p0 + p1) {
        arrivals = 1;
    } else {
        // combine all other, smaller probabilities (P(2), P(3), etc.) into "2 or more".
        arrivals = 2;
    }
    return arrivals;
}

// add to back
void enqueue(BankQueue *q, int minute) {
    Customer *new_guy = (Customer *)malloc(sizeof(Customer));
    if (new_guy == NULL) return; 

    new_guy->arrival_time = minute;
    new_guy->service_time_needed = (rand() % 2) + 2; 
    new_guy->next = NULL;

    if (q->back == NULL) {
        q->front = new_guy;
        q->back = new_guy;
    } else {
        q->back->next = new_guy;
        q->back = new_guy;
    }
    q->count++;
}

Customer *dequeue(BankQueue *q) {
    if (q->front == NULL) return NULL;

    Customer *served = q->front;
    
    q->front = q->front->next;

    if (q->front == NULL) {
        q->back = NULL;
    }
    q->count--;
    return served; 
}

int compare_ints(const void *a, const void *b) {
    return (*(int *)a - *(int *)b);
}

void analyze_data(int *arr, int size) {
    long long sum = 0;
    int max_wait = 0;

    // find sum and max
    for (int i = 0; i < size; i++) {
        sum += arr[i];
        if (arr[i] > max_wait) max_wait = arr[i];
    }

    printf("\n final analysis \n");
    printf("Total Customers Served: %d\n", size);

    // Mean
    double mean = (double)sum / size;
    printf("Mean (Average) Wait Time: %.2f minutes\n", mean);

    // Median (after sorting)
    qsort(arr, size, sizeof(int), compare_ints);
    double median = (size % 2 == 1) ? arr[size / 2] : (arr[size / 2 - 1] + arr[size / 2]) / 2.0;
    printf("Median Wait Time: %.1f minutes\n", median);

    // Mode
    int max_freq = 0;
    int mode = -1;
    for (int i = 0; i < size; i++) {
        int current_freq = 0;
        for (int j = 0; j < size; j++) {
            if (arr[j] == arr[i]) current_freq++;
        }
        if (current_freq > max_freq) {
            max_freq = current_freq;
            mode = arr[i];
        }
    }
    printf("Mode Wait Time: %d minutes\n", mode);

    // Standard deviation
    double sum_sq_diff = 0.0;
    for (int i = 0; i < size; i++) {
        sum_sq_diff += pow(arr[i] - mean, 2);
    }
    double std_dev = sqrt(sum_sq_diff / size);
    printf("Standard Deviation : %.2f minutes\n", std_dev);

    // Max Wait
    printf("Longest Wait Time: %d minutes\n", max_wait);
}