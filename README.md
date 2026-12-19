### about:
project has 2 concurrent TCP server implementations in C++:
- thread for each connection
- epoll
and a TypeScript client.

message protocol:
- 4 bytes - message length
- 1 byte - type (possible values: c/p/s/x)
- variable bytes - payload

possible message type values:
- c: create topic
- p: publish
- s: subscribe
- x: close connection
