### about:
project has 2 concurrent TCP server implementations in C++:
- thread for each connection
- epoll
and a TypeScript client.

message protocol:
- 4 bytes: payload length
- 1 byte: type (possible values: c/p/s/u/x)
- payload length bytes: payload

possible message type values:
- c: create topic
- p: publish
- s: subscribe
- u: unsubscribe
- x: close connection

payloads for different message types:
- create:
  - payload length bytes: topic name
- publish:
  - 4 bytes: topic name length (has to be less than payload length)
  - topic name length bytes: topic name
  - rest: message to publish
- subscribe:
  - payload length bytes: topic name
