// Models.h
// Plain records stored in the data structures: Post and Message.
#ifndef MODELS_H
#define MODELS_H

#include <string>

class Post {
public:
    int         id;
    int         authorId;
    long long   timestamp;   // seconds since 1 Jan 1970 (Unix time)
    std::string text;

    Post(int id_, int author, long long ts, const std::string& t)
        : id(id_), authorId(author), timestamp(ts), text(t) {}
};

class Message {
public:
    int         senderId;
    int         receiverId;
    long long   timestamp;
    std::string text;
    bool        read;

    Message(int from, int to, long long ts, const std::string& t, bool r)
        : senderId(from), receiverId(to), timestamp(ts), text(t), read(r) {}
};

#endif
