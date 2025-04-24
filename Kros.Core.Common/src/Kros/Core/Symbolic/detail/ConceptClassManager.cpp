#include "ConceptClassManager.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core::detail;

unordered_map<type_index, move_only_any> ConceptClassManager::gConceptClassAdapters;
