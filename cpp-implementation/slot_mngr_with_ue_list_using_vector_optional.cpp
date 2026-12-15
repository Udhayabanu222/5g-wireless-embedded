#include <cstdint>
#include <iostream>
#include <memory>
#include <vector>
#include <optional>
#include <utility>


class UeScheldInfo {
  public:
      uint16_t rnti;
      uint16_t start_rb;
      uint16_t num_rb;
      uint8_t mcs;
};

class SlotConfigManager {
  private:
      size_t max_ues_;
      std::vector<UeScheldInfo> ue_list_;
      //std::vector<UeScheldInfo, std::allocator<UeScheldInfo>> ue_list_;


  public:
      // parameter constructor
      SlotConfigManager(size_t max_ues)
            : max_ues_(max_ues) {
              ue_list_.reserve(max_ues);
               std::cout << "Parameter constructor called" << std::endl;
              }
      //copy ctor
      SlotConfigManager(const SlotConfigManager& other_ref) 
            : max_ues_(other_ref.max_ues_),
              ue_list_(other_ref.ue_list_) {
                std::cout <<" Copy constructor" << std::endl;
              }

      // MOve ctor
      SlotConfigManager (SlotConfigManager&& other_ref) noexcept 
            : max_ues_(other_ref.max_ues_),
              ue_list_(std::move(other_ref.ue_list_)){
                other_ref.max_ues_ = 0;
                std::cout << "MOve ctor" << std::endl;
              }
      //Dtor
      ~SlotConfigManager() {
        std::cout <<"Dtor" <<std::endl;
      }
      
      bool addUe(const UeScheldInfo& other_ref){
           if(ue_list_.size() >= max_ues_) return false;
           ue_list_.push_back(other_ref);
           std::cout << " UE added " << std::endl;
           return true;
      }

      const UeScheldInfo* getUePtr(size_t idx) const{
        if(idx >= ue_list_.size()) return nullptr;
        return (&ue_list_[idx]);
      }

      std::optional<uint16_t> getUeRnti(size_t idx) const{
        if(idx >= ue_list_.size()) return std::nullopt;
        return (ue_list_[idx].rnti);
      }

      size_t getUeListSize(void) const{
         return this->ue_list_.size();
      }

};

int main()
{
  SlotConfigManager slot1(4);
  std::cout << "ue_list SLOT 1 No of UE in UeList "<< slot1.getUeListSize() <<std::endl;

    UeScheldInfo ue1 = {10,20,30,40};
  slot1.addUe(ue1);
    SlotConfigManager slot2 = slot1;
 // UeScheldInfo ue2 = ;
  //UeScheldInfo& ue1_ref = ue1;
  slot2.addUe({4,2,3,5});
  std::cout << "ue_list SLOT 2 No of UE in UeList"<< \
                slot2.getUeListSize() <<std::endl; 
  const UeScheldInfo* ptr = slot1.getUePtr(0);
    if (ptr != nullptr) {
        std::cout << "RNTI: " << ptr->rnti
                  << " MCS: " << (int)ptr->mcs << std::endl;
    } 
  SlotConfigManager slot3 = std::move(slot1);
  std::cout << "ue_list SLOT 3 No of UE in UeList"<< \
               slot3.getUeListSize() <<std::endl;  

  return 0;
}
