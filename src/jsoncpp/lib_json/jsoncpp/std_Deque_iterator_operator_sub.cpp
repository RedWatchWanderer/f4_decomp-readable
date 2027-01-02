#include "f4_common.h"
#include <deque>
// jsoncpp types (public jsoncpp layout; the game links jsoncpp).  src: modding community (Buffout 4 PDB)
#include <string>

namespace Json {
class Value;

}
// std::_Deque_iterator<...Json::Value*...>::operator-  // src: modding community (Buffout 4 PDB)
template std::deque<Json::Value*>::iterator std::deque<Json::Value*>::iterator::operator-(std::deque<Json::Value*>::difference_type) const;
