# docker build -t my_server:1.0 .
# docker run -d -p 80:81 -v $(pwd)/nginx/nginx.conf:/etc/nginx/nginx.conf my_server:1.0
# dockle --accept-key NGINX_GPGKEYS --accept-key NGINX_GPGKEY_PATH my_server:1.0

FROM nginx:1.31.0

RUN apt-get update && apt-get install -y gcc libfcgi-dev spawn-fcgi && rm -rf /var/lib/apt/lists/*

COPY server/server.c /app/server.c

COPY nginx/nginx.conf /etc/nginx/nginx.conf

RUN gcc -Wall -Werror -Wextra /app/server.c -o /app/server -lfcgi \
    && rm /app/server.c

RUN useradd -r nginx_user \
    && chown -R nginx_user /var/cache/nginx /var/log/nginx /etc/nginx /app \
    && touch /var/run/nginx.pid \
    && chown nginx_user /var/run/nginx.pid

USER nginx_user

CMD ["sh", "-c", "spawn-fcgi -p 8080 /app/server && nginx -g 'daemon off;'"]