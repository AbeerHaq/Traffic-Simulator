#ifndef QUEUE_H
#define QUEUE_H

#include "Config.h"

struct EmergencyRequest
{
    RequestType type;
    int location;
    int destination;
};

struct QueueNode
{
    EmergencyRequest data;
    QueueNode* next;
};

class Queue
{
public:
    Queue();
    ~Queue();
    Queue(const Queue&) = delete;
    Queue& operator=(const Queue&) = delete;

    void enqueue(const EmergencyRequest& request);
    bool dequeue(EmergencyRequest& request);
    bool peek(EmergencyRequest& request) const;
    bool getAt(int index, EmergencyRequest& request) const;
    bool isEmpty() const { return count == 0; }
    int size() const { return count; }
    void clear();

private:
    QueueNode* front;
    QueueNode* back;
    int count;
};

#endif
