### about:
project has 2 concurrent TCP server implementations in C++:
- thread for each connection
- epoll
and a TypeScript client.

message protocol:
- 4 bytes - message length
- 1 byte - type
- variable bytes - payload
