#include <cstdint>
#include <unordered_map>
#include <iostream>
#include <optional>

//by default structure in c++ data member are public
struct UeCtxt{
  uint16_t rnti;
  uint8_t cqi;
  uint16_t buff_bytes;
};

class UeList {
  private:
    uint16_t max_ue_;
    std::unordered_map<uint16_t, UeCtxt> ue_map_;

  public:
    //Ctor
    UeList(uint16_t max_ue = 0) : max_ue_(max_ue) {
      /* before this point unordered map ue_map_ is empty hash table*/
      ue_map_.reserve(max_ue); 
      //avoid rehashing or collision, at this point hash table is max ue continour heap array of bucket reseved
      std::cout << "Ctor max ue " << max_ue_ << std::endl;
    }
    ~UeList() { 
      max_ue_ = 0;
      std::cout << "Dtor max ue " << max_ue_ << std::endl; 
      // all container or normal datat type static one takes care of freeing those memory at destructor right? except heapdym memory defined my programer without using container or smart pointer then destructor need to takes care of freeing explicitly by programmer. rigth, ? for unordered map heap allocate of reserve is taken care at destrcutor automattically to free?
    }
    void upsertUe(uint16_t rnti, uint8_t cqi, uint16_t buff_byte) {
      ue_map_[rnti] = UeCtxt{rnti, cqi, buff_byte}; // overwrite the map value if key already exist, node ptr tracks are handled inside container STL
    }
    std::optional<uint8_t> getCqi (uint16_t key) const{
      auto i_node_ptr = ue_map_.find(key); // same as std::unordered_map<uint16_t , UeCtxt> *i_node_ptr = ue_map_.find(key);
      if (i_node_ptr == ue_map_.end()) return std::nullopt;
      return i_node_ptr->second.cqi;
    }
    bool removeUe(uint16_t key){
      auto i_node_ptr = ue_map_.find(key);
      if(i_node_ptr == ue_map_.end()) return false;
      ue_map_.erase(key);
      return true;// bcuz erasing key which not exist will throw error, so do check key is already available in above if check, needed for clean code?.. ohh i saw erase(key return 0, if not exist, return 1 if erasedsuceed, so retunr of erase >0 return fine, so no runtime error or exception)
    }
    //range based loop
    void printAllUe(void) const {
      std::cout <<"MAxUE " << max_ue_ << " num of active UE within Max " << ue_map_.size() << std::endl;
      for(const auto& ref : ue_map_){
        std::cout << "Key : RNTI " << std::hex << ref.first \
                  << "Value : RNTI, CQI, Buff bytes " \
                  << ref.second.rnti << "," <<std::dec\
                  << (int)ref.second.cqi << ',' \
                  <<ref.second.buff_bytes \
                  << std::endl;
      }
    }
};

int main(void)
{
  //UeList ue_list1; //bcuz no arg passed, default max_ue = 0 assigned, reserve(0) will not crash rigth?
  UeList ue_list(4);
  ue_list.upsertUe(0x4601, 12, 1024);
  ue_list.upsertUe(0x4602, 9, 512);
  ue_list.printAllUe();
  auto temp_cqi = ue_list.getCqi(0x4601);
  //if((temp_cqi) == std::nullopt)
  if(!temp_cqi.has_value())
  {
    std::cout<< "Key : RNTI: 0x4601 Not exist" << std::endl;
  }
  else {
  std::cout << "Key: RNti 0x4601 CQI " << (int)*temp_cqi <<std::endl;
  }
  ue_list.removeUe(0x4601);
  ue_list.printAllUe();    

}

