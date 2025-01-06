#include "ConceptClassManager.hpp"

using namespace std;
using namespace Kros::Core::detail;

unordered_map<type_index, any> ConceptClassManager::gConceptClassAdapters;
