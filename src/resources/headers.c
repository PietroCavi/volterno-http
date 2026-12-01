#include "resources.h"

const size_t http_headers_len = 6;

const http_header http_headers[] = {
    {
        .file_type = "html",
        .header = "HTTP/1.1 200 OK\r\nContent-Type: text/html\r\n"
    },
    {
        .file_type = "css",
        .header = "HTTP/1.1 200 OK\r\nContent-Type: text/css\r\n"
    },
    {
        .file_type = "javascript",
        .header = "HTTP/1.1 200 OK\r\nContent-Type: text/javascript\r\n"
    },
    {
        .file_type = "wasm",
        .header = "HTTP/1.1 200 OK\r\nContent-Type: application/wasm\r\n"
    },
    {
        .file_type = "json",
        .header = "HTTP/1.1 200 OK\r\nContent-Type: application/json\r\n"
    },
    {
        .file_type = "jpeg",
        .header = "HTTP/1.1 200 OK\r\nContent-Type: image/jpeg\r\n"
    },
};

#define streq(A,B) (strcmp(A,B) == 0)
int get_header_index(char* resource_path){
    char* extension = calloc(strlen(resource_path),sizeof(char));
    
    int dot_index = -1;
    for(int i=strlen(resource_path)-1;i>=0;i--){
        if(resource_path[i] == '.'){
            dot_index = i;
            break;
        }
        else if(resource_path[i] == '/'){
            break; 
        }
    }

    if(dot_index == -1){
        free(extension);
        return -1;
    }

    strcpy(extension,resource_path+dot_index+1);

    for(size_t i=0;i<http_headers_len;i++){
        if(streq(extension,http_headers[i].file_type)){
            free(extension);
            return i;
        }
    }

    free(extension);
    return -1;

}
#undef streq
