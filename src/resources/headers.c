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
