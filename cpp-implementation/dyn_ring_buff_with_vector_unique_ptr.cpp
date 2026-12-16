// Dynamic Ring buffer for SPSC, MPMC, Ring buffer is allocated in heap dynamically at runtime, Descriptor is stored in the ring buffer with (unique ptr holding the actual payload address, size of actual payload)
#include <cstdint>
#include <cstddef>
#include <cstring>
#include <iostream>
#include <system_error>
#include <unistd.h>
#include <vector>
#include <mutex>
#include <memory>

struct Desc
{
    std::unique_ptr<uint8_t []> u_ptr;
    std::size_t len;
};

class DynRingBuffer
{
    public:
        explicit DynRingBuffer(std::size_t cap);
        bool push(Desc&& ref_desc) noexcept;
        bool pop(Desc& ref_desc);
        std::size_t getSize(void);
    private:
        std::size_t capacity_;
        std::size_t write_idx_;
        std::size_t read_idx_;
        std::size_t count_;
        std::vector<Desc> ring_buff_;
        mutable std::mutex mtx_;
};

DynRingBuffer::DynRingBuffer(std::size_t cap)
{
    capacity_ = cap;
    write_idx_ = 0;
    read_idx_ = 0;
    count_ = 0;
    ring_buff_.resize(cap);
    std::cout << "Ctor : " <<(int)ring_buff_.capacity() << " , " << (int)ring_buff_.size() <<std::endl;
}

bool DynRingBuffer::push(Desc && ref_desc) noexcept
{
    //set lock guard with mutex
    std::lock_guard<std::mutex> lg(mtx_);
    //check if full
    if((count_ == capacity_) || (capacity_ == 0)) return false;
    //move assignement operator  not move constructor
    ring_buff_[write_idx_] = std::move(ref_desc);

    write_idx_ = (write_idx_ + 1) % capacity_;
    ++count_;
    return true;
}

bool DynRingBuffer::pop(Desc & ref_desc)
{
    //set lock guard with mutex
    std::lock_guard<std::mutex> lg(mtx_);
    //check if empty
    if(count_ == 0) return false;
    //move assignement operator  not move constructor
    ref_desc = std::move(ring_buff_[read_idx_]);

    read_idx_ = (read_idx_ + 1) % capacity_;
    --count_;
    return true;
}

std::size_t DynRingBuffer::getSize(void)
{
    return ring_buff_.size();
}
int main()
{
    DynRingBuffer dyn_ring_buf(10);
    
    //std::unique_ptr<uint8_t []> payload_addr = std::make_unique<uint8_t []>(8);
    //auto payload_addr = std::make_unique<uint8_t []>(8);
    //payload_addr[0] = 0xAA;
    Desc tx;
    tx.len = 8;
    tx.u_ptr = std::make_unique<uint8_t []>(tx.len);
    tx.u_ptr[0] = 0xAA;

    if(dyn_ring_buf.push(std::move(tx)))
    //if(dyn_ring_buf.push({std::make_unique<uint8_t []>(8), 8}))
    {
        std::cout << " Pushed Desc ownership from producer/push API caller to Ring Buff " << std::endl;
    }


    Desc rx;
    if(dyn_ring_buf.pop(rx))
    {
        std::cout << "Poped Desc ownership from Ring buff to pop API caller/consumer " <<std::endl;
        std::cout << " Rx Payload : 0x" << std::hex << (int)rx.u_ptr[0] << std::dec << std::endl;
        std::cout << "ring_buff_.size() is " << dyn_ring_buf.getSize() <<std::endl;
    }
}
