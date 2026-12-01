#include "error_handling.h"

void send_error(int sock, const char *status_line) {
    char buf[256];
    int n = snprintf(buf, sizeof buf,
        "HTTP/1.1 %s\r\n"
        "Content-Length: 0\r\n"
        "Connection: close\r\n"
        "\r\n", status_line);
    send(sock, buf, n, MSG_NOSIGNAL);
}

void throw_error(char* error_msg){

    fprintf(stderr,"%s\n",error_msg);

    exit(EXIT_FAILURE);

}

void log_error(char* error_msg){

    fprintf(stderr,"%s\n",error_msg);

}
