#include <iostream>
using namespace std;

#define int long long

struct custom_hash{
    static int prime=2654435761u;
    static int bigPrime = 1e9+7;
    int operator()(int key){
        key=(key%bigPrime+bigPrime)%bigPrime;
        return key*prime;
    }
    int operator()(const string& key){
        
        int n=key.length();
        int ans=0;
        for(auto it:key){
            ans=(ans*31 + (it-'a'))%bigPrime;
        }
        return ans;
    }
};

enum STATE {EMPTY, OCCUPIED, DELETED};

template <typename K, typename V>
struct Node{
    K key;
    V value;
    STATE state;

    Node(){
        state=EMPTY;
    }

    Node(K key){
        this->key = key;
        this->value = V();
        state=OCCUPIED;
    }

    Node(K key, V value){
        this->key = key;
        this->value = value;
        state=OCCUPIED;
    }
};

template <typename K, typename V>
class LinearProbingHashMap{
    private :
    int size;
    int capacity;
    custom_hash hasher;
    float loading_factor = 0.5;
    vector<Node<K,V>> buckets;

    void resize(){
        vector<Node> newBuckets = vector<Node<K,V>>(capacity*2, Node<K,V>());
        int newCapacity = capacity<<1;
        for(int i=0;i<capacity;i++){
            int key = buckets[i].key;
            int value=buckets[i].value;
            if(buckets[i].state==OCCUPIED) {
                int ind = hasher(key)&(newCapacity-1);
                while(buckets[ind].state==OCCUPIED) ind=(index+1)&(newCapacity-1);
                newBuckets[ind]= Node<K,V>(key, value);
            }
        }
        capacity=newCapacity;
    }

    public :

    LinearProbingHashMap(){
        capacity=1<<15;
        size=0;
        buckets = vector<Node<K,V>>(capacity, Node<K,V>());
    }

    int getSize(){
        return this->size;
    }

    V& operator[](const K&key){
        if(size>=capacity*loading_factor) resize();// if size has reached capacity , we are resizing cause anyway we would have
        // to resize in the next intervals
        int hash = hasher(key);
        int index=hash&(capacity-1);
        while(buckets[index].state!=EMPTY && buckets[index].key!=key) index=(index+1)&(capacity-1);
        if(buckets[index].key==key) return buckets[index].value;
        size++;
        return buckets[index]= Node<K,V>(key);
    }

    bool erase(const K& key){
        int hash = hasher(key);
        int index=hash&(capacity-1);
        int count=0;
        while(buckets[index].state!=EMPTY  && buckets[index].key!=key && count<capacity) 
        count++, index=(index+1)&(capacity-1);
        if(count==capacity) return false;
        buckets[index].state = DELETED;
        return true;
    }
};

int32_t main(){

}