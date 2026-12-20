#pragma once
#include "list.hpp"
#include <boost/functional/hash.hpp>
#include <cmath>
#include <vector>

template <typename K, typename V>
class Hash_map{
    using pair_ = std::pair<K, V>;
    using List = DoubleLinkedList<pair_>;

    private:
        std::vector<List> buckets;
        size_t size_;
        float max_load_factor_;
        boost::hash<K> hasher;
    public:
        class iterator {
            friend class const_iterator;

            Hash_map* map_;
            size_t bucket_idx_;
            typename List::iterator elem_it_;

        public:
            iterator(Hash_map* map, size_t idx, typename List::iterator it)
                : map_(map), bucket_idx_(idx), elem_it_(it) {
                skip_empty();
            }

            iterator(Hash_map* map, size_t idx)
                : map_(map), bucket_idx_(idx), elem_it_() {
                skip_empty();
            }

            void skip_empty() {
                while (bucket_idx_ < map_->buckets.size() &&
                    elem_it_ == map_->buckets[bucket_idx_].end()) {
                    ++bucket_idx_;
                    if (bucket_idx_ < map_->buckets.size())
                        elem_it_ = map_->buckets[bucket_idx_].begin();
                }
            }

            auto& operator*() const { return *elem_it_; }
            auto* operator->() const { return &(*elem_it_); }

            iterator& operator++() {
                ++elem_it_;
                skip_empty();
                return *this;
            }

            iterator operator++(int) {
                iterator tmp = *this;
                ++(*this);
                return tmp;
            }

            bool operator==(const iterator& other) const {
                return map_ == other.map_ &&
                    bucket_idx_ == other.bucket_idx_ &&
                    elem_it_ == other.elem_it_;
            }

            bool operator!=(const iterator& other) const {
                return !(*this == other);
            }
        };
        class const_iterator {
            friend class Hash_map;

            const Hash_map* map_;
            size_t bucket_idx_;
            typename List::const_iterator elem_it_;

        public:
            const_iterator(const Hash_map* map, size_t idx, typename List::const_iterator it)
                : map_(map), bucket_idx_(idx), elem_it_(it) {
                skip_empty();
            }

            const_iterator(const Hash_map* map, size_t idx)
                : map_(map), bucket_idx_(idx), elem_it_() {
                skip_empty();
            }

            const_iterator(const iterator& it)
                : map_(it.map_), bucket_idx_(it.bucket_idx_), elem_it_(it.elem_it_) {}

            void skip_empty() {
                while (bucket_idx_ < map_->buckets.size() &&
                    elem_it_ == map_->buckets[bucket_idx_].cend()) {
                    ++bucket_idx_;
                    if (bucket_idx_ < map_->buckets.size())
                        elem_it_ = map_->buckets[bucket_idx_].cbegin();
                }
            }

            const auto& operator*() const { return *elem_it_; }
            const auto* operator->() const { return &(*elem_it_); }

            const_iterator& operator++() {
                ++elem_it_;
                skip_empty();
                return *this;
            }

            const_iterator operator++(int) {
                const_iterator tmp = *this;
                ++(*this);
                return tmp;
            }

            bool operator==(const const_iterator& other) const {
                return map_ == other.map_ &&
                    bucket_idx_ == other.bucket_idx_ &&
                    elem_it_ == other.elem_it_;
            }

            bool operator!=(const const_iterator& other) const {
                return !(*this == other);
            }
        };
        Hash_map() : buckets(4), size_(0), max_load_factor_(1.5f) {}

        explicit Hash_map(const size_t& init_size) :
        buckets(init_size == 0 ? 1 : init_size),
        size_(0),
        max_load_factor_(1.5f) {}

        ~Hash_map() = default;

        Hash_map(const Hash_map& other) :
            buckets(other.buckets),
            size_(other.size_),
            max_load_factor_(other.max_load_factor_) {}

        Hash_map(Hash_map&& other) noexcept:
            buckets(std::move(other.buckets)),
            size_(other.size_),
            max_load_factor_(other.max_load_factor_)
            {
                other.size_ = 0;
                other.max_load_factor_ = 1.5f;
            }

        Hash_map& operator=(const Hash_map& other) {
            Hash_map temp(other);
            temp.swap(*this);
            return *this;
        }

        Hash_map& operator=(Hash_map&& other) noexcept{
            if(this != &other){
                Hash_map temp(std::move(other));
                temp.swap(*this);
            }
            return *this;
        }

        size_t bucket_index(const K& key) const {
            if(buckets.size() == 0) throw std::out_of_range("Hash_map: buckets is empty");
            return hasher(key) % buckets.size();
        }

        void swap(Hash_map& other) noexcept{
            std::swap(this->buckets, other.buckets);
            std::swap(this->size_, other.size_);
            std::swap(this->max_load_factor_, other.max_load_factor_);
        }

        bool empty() const { return size_ == 0; }
        size_t size() const{ return size_; }
        size_t bucket_count() const { return buckets.size(); }
        float load_factor() const
        {
            if(buckets.size() != 0)
                return static_cast<float>(size_) / static_cast<float>(bucket_count());
            return 0.0f;
        }
        float get_max_load_factor() const { return max_load_factor_; }
        void set_max_load_factor(const float& value) 
        {
            if(value > 0)
                max_load_factor_ = value;
        }
        /****************************************************************************************/
        void insert(const K& key,const V& value)
        {
           if(static_cast<float>(size_ + 1) / static_cast<float>(bucket_count()) > max_load_factor_){
                rehash(buckets.size() * 2);
            }
            size_t index = bucket_index(key);
            List& bucket = buckets[index];
            for(auto& p : bucket){
                if(p.first == key) return;
            }
            bucket.push_back(pair_(key, value));
            ++size_;
        }

        void rehash(size_t new_count){
            if(new_count == 0) new_count = 1;
            std::vector<List> new_buckets(new_count);
            for(auto& bucket : buckets){
                for(auto& p : bucket){
                    size_t index = hasher(p.first) % new_count;
                    new_buckets[index].push_back(p);
                }
            }
            buckets.swap(new_buckets);
        }

        iterator find(const K& key) {
            if (buckets.empty()) return end();
            size_t index = bucket_index(key);
            List& bucket = buckets[index];
            for (auto it = bucket.begin(); it != bucket.end(); ++it) {
                if (it->first == key)
                    return iterator(this, index, it);
            }
            return end();
        }

        const_iterator find(const K& key) const {
            if (buckets.empty()) return end();
            size_t index = bucket_index(key);
            const List& bucket = buckets[index];
            for (auto it = bucket.cbegin(); it != bucket.cend(); ++it) {
                if (it->first == key)
                    return const_iterator(this, index, it);
            }
            return end();
        }

        bool erase(const K& key){
            if(buckets.empty()) return false;
            size_t index = bucket_index(key);
            List& bucket = buckets[index];
            size_t i = 0;
            for(auto it = bucket.begin(); it != bucket.end(); ++it, ++i){
                if(it->first == key) {
                    bucket.erase(i);
                    --size_;
                    return true;
                }
            }
            return false;
        }

        V& at(const K& key) {
        auto it = find(key);
        if (it == end())
            throw std::out_of_range("Hash_map: key not found");
        return it->second;
        }

        const V& at(const K& key) const {
            auto it = find(key);
            if (it == end())
                throw std::out_of_range("Hash_map: key not found");
            return it->second;
        }

        V& operator[](const K& key)
        {
            if(static_cast<float>(size_ + 1) / static_cast<float>(bucket_count()) > max_load_factor_){
                rehash(buckets.size() * 2);
            }
            List& bucket = buckets[bucket_index(key)];
            for(auto& p : bucket){
                if(p.first == key) return p.second;
            }
            bucket.push_back(pair_(key, V{}));
            ++size_;
            return bucket.back().second;
        }

        size_t count(const K& key) const{
            if(buckets.empty()) return 0;
            size_t index = bucket_index(key);
            const List& bucket = buckets[index];
            size_t n = 0;
            for(const auto& p : bucket){
                if(p.first == key) ++n;
            }
            return n;
        }

        void reserve(size_t count){
            size_t need_size = static_cast<size_t>(std::ceil(static_cast<double>(count) / static_cast<double>(max_load_factor_)));
            if(need_size > buckets.size()){
                rehash(need_size);
            }
        }

        iterator begin() {
            if (buckets.empty()) return end();
            return iterator(this, 0, buckets[0].begin());
        }

        const_iterator begin() const {
            if (buckets.empty()) return end();
            return const_iterator(this, 0, buckets[0].cbegin());
        }

        iterator end() {
            return iterator(this, buckets.size());
        }

        const_iterator end() const {
            return const_iterator(this, buckets.size());
        }

        const_iterator cbegin() const { return begin(); }
        const_iterator cend() const { return end(); }

        

        
};

