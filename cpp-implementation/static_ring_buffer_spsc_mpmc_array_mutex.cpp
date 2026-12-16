#include <array>
#include <cstdint>
#include <iostream>
#include <mutex>
#include <cstddef>


struct Packet
{
    uint16_t rnti;
    uint16_t len;  
};

class RingBuffer
{

  public:
      static constexpr std::size_t CAPACITY = 4;
      bool push(const Packet& ref);
      bool pop(Packet* out);
  private:
      std::size_t read_idx_ = 0;
      std::size_t write_idx_ = 0;
      std::size_t count_ = 0;
      std::array<Packet, CAPACITY> buf_{};
      mutable std::mutex mtx_;

};

bool RingBuffer::push(const Packet& ref)
{
    std::lock_guard<std::mutex> lock(mtx_);
    if(count_ == CAPACITY) return false;

    buf_[write_idx_] = ref;

    write_idx_ = (write_idx_ + 1) % CAPACITY;
    ++count_;
    return true;
}

bool RingBuffer::pop(Packet* out_ptr)
{
    std::lock_guard<std::mutex> lock(mtx_);
    if(out_ptr == nullptr) return false;
    if(count_ == 0) return false;
    
    *out_ptr = buf_[read_idx_];

    read_idx_ = (read_idx_ + 1) % CAPACITY;
    --count_;
    return true;
}

int main()
{
    RingBuffer rb;
    rb.push({0x4601, 4});
    rb.push({0x4602, 6});
    Packet pop_out;
    while(rb.pop(&pop_out))
    {
        std::cout << " POP out RNTI " << pop_out.rnti <<  std::endl;
        std::cout << " POP out len " << pop_out.len << std::endl;
    }
}
