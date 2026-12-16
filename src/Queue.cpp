#include "Queue.h"

Queue::Queue()
{
    front = nullptr;
    back = nullptr;
    count = 0;
}

Queue::~Queue()
{
    clear();
}

void Queue::enqueue(const EmergencyRequest& request)
{
    QueueNode* newNode = new QueueNode;
    newNode->data = request;
    newNode->next = nullptr;

    if (back == nullptr)
        front = newNode;
    else
        back->next = newNode;
    back = newNode;
    count++;
}

bool Queue::dequeue(EmergencyRequest& request)
{
    if (front == nullptr)
        return false;

    QueueNode* oldFront = front;
    request = oldFront->data;
    front = oldFront->next;
    if (front == nullptr)
        back = nullptr;
    delete oldFront;
    count--;
    return true;
}

bool Queue::peek(EmergencyRequest& request) const
{
    if (front == nullptr)
        return false;
    request = front->data;
    return true;
}

bool Queue::getAt(int index, EmergencyRequest& request) const
{
    if (index < 0 || index >= count)
        return false;

    QueueNode* node = front;
    for (int i = 0; i < index; i++)
        node = node->next;
    request = node->data;
    return true;
}

void Queue::clear()
{
    EmergencyRequest ignored;
    while (dequeue(ignored))
    {
    }
}
