
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Function from sendData.c
void sendDataToServer(const char *php_url, const char *username, int min_val, int max_val);

int main() {
    srand(time(NULL));
    
    // Generate random numbers 0-100
    int val1 = rand() % 101;
    int val2 = rand() % 101;
    
    // Ensure min < max
    int min_val = (val1 < val2) ? val1 : val2;
    int max_val = (val1 > val2) ? val1 : val2;
    
    // CRITICAL: Your PHP URL - this tells your program where to send data
    const char *php_url = "http://www.cc.puv.fi/~e2401841/receive_data.php";
    const char *username = "gtest";
    
    printf("=== CURL PROJECT ===\n");
    printf("Username: %s\n", username);
    printf("Min: %d, Max: %d\n", min_val, max_val);
    printf("Sending to: %s\n", php_url);
    printf("====================\n");
    
    // Call function from sendData.c
    sendDataToServer(php_url, username, min_val, max_val);
    
    return 0;
}
