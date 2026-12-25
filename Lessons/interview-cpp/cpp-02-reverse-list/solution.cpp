struct Node {
    int value;
    Node* next;
};

// Reverse the list in place and return its new head
Node* reverse(Node* head)
{
    Node* prev = nullptr;
    while (head) {
        Node* next = head->next;
        head->next = prev;
        prev = head;
        head = next;
    }
    return prev;
}
