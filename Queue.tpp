template <typename T, typename Node>
SinglyLinkedList<T, Node>::~SinglyLinkedList() {
    while (head != nullptr) {
        Node* node = head;
        head = head->next;
        delete node;
    }
}

template <typename T, typename Node>
bool SinglyLinkedList<T, Node>::empty() const {
    return head == nullptr;
}

template <typename T, typename Node>
void SinglyLinkedList<T, Node>::addToTail(const T& value) {
    Node* node = new Node{value};
    if (tail == nullptr) {
        head = node;
    } else {
        tail->next = node;
    }
    tail = node;
}

template <typename T>
void DoublyLinkedList<T>::addToTail(const T& value) {
    DoubleNode<T>* previous = this->tail;
    SinglyLinkedList<T, DoubleNode<T>>::addToTail(value);
    this->tail->prev = previous;
}

template <typename T>
void DoublyLinkedList<T>::remove(DoubleNode<T>* node) {
    if (node->prev == nullptr) {
        this->head = node->next;
    } else {
        node->prev->next = node->next;
    }
    if (node->next == nullptr) {
        this->tail = node->prev;
    } else {
        node->next->prev = node->prev;
    }
    delete node;
}

template <typename T>
void Queue<T>::push(const T& value) {
    this->addToTail(value);
}

template <typename T>
T Queue<T>::pop() {
    T value = this->head->value;
    this->remove(this->head);
    return value;
}
