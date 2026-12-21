#pragma once
#include <iostream>
#include <memory>
#include <algorithm>
#include <stdexcept>
#include <type_traits>

template <typename T> class DoubleLinkedListIterator;
template <typename T> class ConstDoubleLinkedListIterator;

template <typename T>
struct TemplateNode
{
    std::unique_ptr<TemplateNode> next;
    TemplateNode* prev;
    T data;
};

template <typename T>
class DoubleLinkedList
{
    using node = TemplateNode<T>;
    private:
    std::unique_ptr<node> head = nullptr;
    node* tail = nullptr;
    size_t size_;
    public:
    DoubleLinkedList() : size_(0){
        head = std::make_unique<node>();
        head->next = std::make_unique<node>();
        tail = head->next.get();
        tail->prev = head.get();
    }
    explicit DoubleLinkedList(size_t N) : DoubleLinkedList() {
        for(size_t i = 0; i < N; ++i)
            push_front(T());
    }
    explicit DoubleLinkedList(size_t N, const T& values) : DoubleLinkedList() {
        for(size_t i = 0; i < N; ++i)
            push_front(values);
    }

    ~DoubleLinkedList(){
        clear();
    }
    DoubleLinkedList(DoubleLinkedList&& other):
        head(std::move(other.head)),
        tail(std::move(other.tail)),
        size_(other.size_)
    {
        other.tail = nullptr;
        other.size_ = 0;
    }

    DoubleLinkedList& operator=(DoubleLinkedList&& other){
        if(this != &other){
            DoubleLinkedList temp(std::move(other));
            temp.swap(*this);
        }
        return *this;
    }

    DoubleLinkedList(const DoubleLinkedList& other) : DoubleLinkedList(){
        DoubleLinkedList temp(other.size_);
        auto temp_it = temp.begin();
        for(auto it = other.cbegin();
            it != other.cend();
            ++it, ++temp_it){
                *temp_it = *it; //copy data
            }
        temp.swap(*this);
    }

    DoubleLinkedList& operator=(const DoubleLinkedList& other){
        if(this != &other){
            DoubleLinkedList temp(other);
            temp.swap(*this);
        }
        return *this;
    }

    void swap(DoubleLinkedList& other) noexcept{
        std::swap(this->head, other.head);
        std::swap(this->tail, other.tail);
        std::swap(this->size_, other.size_);
    }

    size_t size() const{
        return size_;
    };

    bool empty() const{
        return (size_ == 0);
    }
    void push_front(const T& value){
        auto first_node = std::make_unique<node>();
        first_node->data = value;
        head->next->prev = first_node.get();

        first_node->next = std::move(head->next);
        first_node->prev = head.get();

        head->next = std::move(first_node);

        ++size_;
    }
    void push_back(const T& value){
        auto first_last_node = std::make_unique<node>();
        first_last_node->data = value;
        node* old_last = tail->prev;
        tail->prev = first_last_node.get();

        first_last_node->next = std::move(old_last->next);
        first_last_node->prev = old_last;
        old_last->next = std::move(first_last_node);
        
        ++size_;
    }

    void pop_front(){
    if(!empty()){
        node* first = head->next.get();
        node* next_node = first->next.get();

        head->next = std::move(first->next);

        if (next_node == tail)
            tail->prev = head.get();
        else
            next_node->prev = head.get();

        --size_;
    }
}

    void pop_back(){
    if(!empty()){
        node* last = tail->prev;
        node* first_last = last->prev;

        first_last->next = std::move(last->next);
        tail->prev = first_last;
        --size_;
    }
}
   
    T getAt(size_t index) const{
        if(index >= size_) throw std::out_of_range("list index out of range");
        size_t n = 0;
        node* ptr = head->next.get();
        while(n != index){
            ptr = ptr->next.get();
            ++n;
        }
        return ptr->data;
    }
    T operator[](size_t index) const{
        return getAt(index);
    }

    node* get_pointer_node(size_t index) const{
        if(index >= size_) throw std::out_of_range("list index out of range");
        size_t n = 0;
        node* ptr = head->next.get();
        while(n != index){
            ptr = ptr->next.get();
            ++n;
        }
        return ptr;
    }

    void insert(size_t pos, const T& value){
        if(pos == size_){
            push_back(value);
            return;
        }
        if(pos == 0){
            push_front(value);
            return;
        }
        node* right = get_pointer_node(pos);
        node* left = right->prev;

        auto new_node = std::make_unique<node>();
        new_node->data = value;

        new_node->prev = left;
        right->prev = new_node.get();
        new_node->next = std::move(left->next);

        left->next = std::move(new_node);
        
        ++size_;
    }

    void erase(size_t pos){
        node* to_delete = get_pointer_node(pos);
        node* left = to_delete->prev;
        node* right = to_delete->next.get();

        left->next = std::move(to_delete->next);
        right->prev = left;
        --size_;
    }

    void clear(){
        if(!head) return;
        while(head->next.get() != tail){ // итеративное удаление вместо рекурсии
            head->next = std::move(head->next->next);
        }
        tail->prev = head.get();
        size_ = 0;
    }

    const T& front() const{
        if(empty())
            throw std::out_of_range("List is empty");
        return head->next->data;
    }

    const T& back() const{
        if(empty())
            throw std::out_of_range("List is empty");
        return tail->prev->data;
    }
    T& front(){
        if(empty())
            throw std::out_of_range("List is empty");
        return head->next->data;
    }

    T& back(){
        if(empty())
            throw std::out_of_range("List is empty");
        return tail->prev->data;
    }

    using iterator = DoubleLinkedListIterator<T>;
    using const_iterator = ConstDoubleLinkedListIterator<T>;
    iterator begin() {
        return iterator(head->next.get());
    }
    iterator end() {
        return iterator(tail);
    }
    const_iterator begin() const {
        return const_iterator(head->next.get());
    }
    const_iterator end() const {
        return const_iterator(tail);
    }
    const_iterator cbegin() const{
        return const_iterator(head->next.get());
    }
    const_iterator cend() const{
        return const_iterator(tail);
    }

};

template <typename T>
class DoubleLinkedListIterator
{
    using node = TemplateNode<T>;
    private:
    node* ptr_;
    public:
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = T*;
    using reference = T&;
    using iterator_category =
    std::bidirectional_iterator_tag;

    friend class ConstDoubleLinkedListIterator<T>;

    DoubleLinkedListIterator() : ptr_(nullptr) {}
    explicit DoubleLinkedListIterator(node* ptr) :
        ptr_(ptr) {}

    DoubleLinkedListIterator& operator++(){
        ptr_ = ptr_->next.get();
        return *this;
    }
    DoubleLinkedListIterator& operator--(){
        ptr_ = ptr_->prev;
        return *this;
    }

    reference operator*() const{
        return (*ptr_).data;
    }
    pointer operator->() const{
        return &(ptr_->data);
    }
    bool operator!=(const DoubleLinkedListIterator& other) const{
        return (*this).ptr_ != other.ptr_;
    }

    bool operator==(const DoubleLinkedListIterator& other) const{
        return (*this).ptr_ == other.ptr_;
    }
};

template <typename T>
class ConstDoubleLinkedListIterator
{
    using node = TemplateNode<T>;
    private:
    const node* ptr_;
    public:
    using value_type = T;
    using difference_type = std::ptrdiff_t;
    using pointer = const T*;
    using reference = const T&;
    using iterator_category =
    std::bidirectional_iterator_tag;

    friend class DoubleLinkedListIterator<T>;
    ConstDoubleLinkedListIterator() : ptr_(nullptr) {}
    explicit ConstDoubleLinkedListIterator(const node* ptr) :
        ptr_(ptr) {}

    ConstDoubleLinkedListIterator& operator++(){
        ptr_ = ptr_->next.get();
        return *this;
    }

    ConstDoubleLinkedListIterator operator++(int){
        ConstDoubleLinkedListIterator it = *this;
        ptr_ = ptr_->next.get();
        return it;
    }
    ConstDoubleLinkedListIterator& operator--(){
        ptr_ = ptr_->prev;
        return *this;
    }
    ConstDoubleLinkedListIterator operator--(int){
        ConstDoubleLinkedListIterator it = *this;
        ptr_ = ptr_->prev;
        return it;
    }

    reference operator*() const{
        return (*ptr_).data;
    }
    pointer operator->() const{
        return &(ptr_->data);
    }
    bool operator!=(const ConstDoubleLinkedListIterator& other) const{
        return (*this).ptr_ != other.ptr_;
    }

    bool operator==(const ConstDoubleLinkedListIterator& other) const{
        return (*this).ptr_ == other.ptr_;
    }
};