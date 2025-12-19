#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <curl/curl.h>
struct ResponseData {
    char *data;
    size_t size;
};

static size_t write_callback(void *ptr, size_t size, size_t nmemb, void *userdata) {
    size_t total_size = size * nmemb;
    struct ResponseData *resp = (struct ResponseData *)userdata;
    
    char *new_data = realloc(resp->data, resp->size + total_size + 1);
    if (!new_data) return 0;
    
    resp->data = new_data;
    memcpy(&(resp->data[resp->size]), ptr, total_size);
    resp->size += total_size;
    resp->data[resp->size] = '\0';
    
    return total_size;
}
void sendDataToServer(const char *php_url, const char *username, int min_val, int max_val) {
    CURL *curl;
    CURLcode res;
    struct ResponseData response;
    
    response.data = malloc(1);
    response.size = 0;
    response.data[0] = '\0';
    
    curl_global_init(CURL_GLOBAL_DEFAULT);
    curl = curl_easy_init();
    
    if (curl) {
        char post_fields[256];
        snprintf(post_fields, sizeof(post_fields), 
                "user=%s&min=%d&max=%d", username, min_val, max_val);
        
        printf("Sending POST data: %s\n", post_fields);

        curl_easy_setopt(curl, CURLOPT_URL, php_url);
  
        curl_easy_setopt(curl, CURLOPT_POSTFIELDS, post_fields);
        
        curl_easy_setopt(curl, CURLOPT_WRITEFUNCTION, write_callback);
        curl_easy_setopt(curl, CURLOPT_WRITEDATA, &response);
       
        curl_easy_setopt(curl, CURLOPT_TIMEOUT, 10L);
       
        res = curl_easy_perform(curl);
        
        if (res != CURLE_OK) {
            fprintf(stderr, "curl_easy_perform() failed: %s\n",
                    curl_easy_strerror(res));
        } else {
            long http_code = 0;
            curl_easy_getinfo(curl, CURLINFO_RESPONSE_CODE, &http_code);
            printf("\n✅ SERVER RESPONSE [HTTP %ld] ===\n", http_code);
            if (response.data && strlen(response.data) > 0) {
                printf("%s\n", response.data);
            } else {
                printf("(Empty response)\n");
            }
            printf("=== END RESPONSE ===\n\n");
        }
        
       
        curl_easy_cleanup(curl);
    }
    
    free(response.data);
    curl_global_cleanup();
}
