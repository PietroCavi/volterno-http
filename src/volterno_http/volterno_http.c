#include "volterno_http.h"

header_code get_header(int new_socket, char* header, size_t header_size){
        ssize_t total_peeked_bytes = 0;
        ssize_t peeked_bytes = 0;
        
        ssize_t total_read_bytes= 0;
        ssize_t read_bytes = 0;

        char* needle_addr = NULL;
        double elapsed_time = 0;
    
        timerone timeout_timer = {0};

        struct timeval tv = { .tv_sec = 1, .tv_usec = 0 };
        setsockopt(new_socket, SOL_SOCKET, SO_RCVTIMEO, &tv, sizeof tv);
        for(;total_peeked_bytes < (ssize_t)header_size && needle_addr == NULL;){
            
            start_timerone(&timeout_timer);
            
            peeked_bytes = recv(new_socket, header+total_peeked_bytes, header_size - total_peeked_bytes, MSG_PEEK);
            if(peeked_bytes <= 0){ 
                int e = errno;                                   // save immediately
                if(e == EAGAIN) 
                    return HEADER_TIMEOUT;
                return HEADER_FAIL;
            }

            total_peeked_bytes += peeked_bytes;
            header[total_peeked_bytes] = '\0';

            needle_addr = strstr(header,"\r\n\r\n");
            if(needle_addr != NULL){
                (needle_addr + strlen("\r\n\r\n"))[0] = '\0';
                
                read_bytes = read(new_socket, header+total_read_bytes, strlen(header)-total_read_bytes);
            }
            else{
                read_bytes = read(new_socket, header+total_read_bytes, peeked_bytes);
            }
            if(read_bytes <= 0){ 
                int e = errno;                                   // save immediately
                if(e == EAGAIN) 
                    return HEADER_TIMEOUT;
                return HEADER_FAIL;
            }
            
            total_read_bytes += read_bytes;
            
            stop_timerone(&timeout_timer);
            elapsed_time += get_timerone(&timeout_timer, "ms");
            if(elapsed_time > 1000){ return HEADER_TIMEOUT; }
        }
        if(needle_addr == NULL){
            return HEADER_TOO_BIG;
            exit(EXIT_FAILURE);
        }

        return HEADER_GOOD;
}

size_t get_file_size(int in_fd) {
    struct stat st;
    if (fstat(in_fd, &st) < 0) {
        return -1;
    }
    return st.st_size;
}

// TODO: refactor this bitch
void handle_get(int socket, char* header){

    char resource_path[256] = {0};
    get_resource_path(header,"GET",resource_path,sizeof(resource_path));
    
    int is_dir = 0;
    int resource_index = get_get_resource(resource_path, &is_dir);
    int header_index;
    char* header_to_send;
    char* file_to_send_path = NULL;
    int file_to_send;
    
    if(resource_index == -1){
        send_error(socket, "404 Not Found");
        return;
    }
       
    http_resource resource = is_dir == 0 ? get_resources[resource_index] : get_dir_resources[resource_index];
    
    if(resource.function != NULL){
        
        function_code execution_outcome = resource.function(socket, header); 
        
        switch(execution_outcome){
            case DONE:
                printf("Function was executed with result: DONE\n");
                break;
            default:
                printf("Function was executed with result: %d\n",execution_outcome);
                break;
        }

        if(execution_outcome == DONE){
            return;
        }

    }
    
    header_index = get_header_index(resource_path);
    header_to_send = header_index != -1 ? http_headers[header_index].header : "HTTP/1.1 200 OK\r\n";
    
    // if is_dir == 1, allora devo creare il real_path
    if(is_dir == 1){
        char file_name[256] = {0};
        int slash_index = 0;
        for(int i=strlen(resource_path)-1;i>=0;i--){
            if(resource_path[i] == '/'){
                slash_index = i;
                break;
            }
        }
        strcpy(file_name,resource_path+slash_index+1);
        
        file_to_send_path = calloc(strlen(resource.real_path)+strlen(file_name)+2,sizeof(char));

        strcat(file_to_send_path,resource.real_path);
        strcat(file_to_send_path,"/");
        strcat(file_to_send_path,file_name);
    }
    else{
        file_to_send_path = resource.real_path;
    }

    file_to_send = open(file_to_send_path,O_RDONLY); 

    if(file_to_send == -1){
        send_error(socket, "404 Not Found");
        return;
    }
    
    send(socket,header_to_send,strlen(header_to_send),0);
    send(socket,"\r\n",strlen("\r\n"),0);
    sendfile(socket,file_to_send,NULL,get_file_size(file_to_send));

    // fallback generale -> inviamo il file -> return
    if(is_dir == 1 && file_to_send_path != NULL){
        free(file_to_send_path);
    }

}

void handle_post(int socket, char* header){
    (void)socket;
    (void)header;
}

void handle_put(int socket, char* header){
    (void)socket;
    (void)header;
}

void handle_delete(int socket, char* header){
    (void)socket;
    (void)header;
}

void handle_patch(int socket, char* header){
    (void)socket;
    (void)header;
}


