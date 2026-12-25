struct Node {
    int value;
    Node* next;
};

// True if following next from head never reaches nullptr
bool has_cycle(Node* head)
{
    Node* slow = head;
    Node* fast = head;
    while (fast && fast->next) {
        slow = slow->next;
        fast = fast->next->next;
        if (slow == fast)
            return true;
    }
    return false;
}
