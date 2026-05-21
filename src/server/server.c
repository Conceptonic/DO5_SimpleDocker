/*
docker run -it -p 81:81 -v $(pwd):/src nginx bash
apt-get update && apt-get install -y gcc libfcgi-dev spawn-fcgi
gcc /src/server/server.c -o /src/server/server -lfcgi
spawn-fcgi -p 8080 /src/server/server
cp /src/nginx/nginx.conf /etc/nginx/nginx.conf
nginx -s reload
*/

#include <fcgi_stdio.h>

    int main() {
  while (FCGI_Accept() >= 0) {
    printf("Content-Type: text/html\r\n\r\nHello, World!");
  }
  return 0;
}