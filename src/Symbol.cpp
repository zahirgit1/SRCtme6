
#include "Symbol.h"
using namespace Netlist;
using namespace std;

Symbol::Symbol(Cell* cell)
        : owner_(cell)
        , shapes_()
    {
    }
     Symbol::~Symbol()
    {
    }
    
 // namespace netlist