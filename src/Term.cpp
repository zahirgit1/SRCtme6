
#include "Term.h"
#include "Net.h"
#include "Cell.h"
#include "Instance.h"
#include  <libxml/xmlreader.h>
#include "XmlUtil.h"
using namespace Netlist;
using namespace std;

Term::Term(Cell* cell, const std::string& name, Direction dir)
  : owner_(cell)
  , name_(name)
  , direction_(dir)
  , type_(External)   
  , net_(NULL)
  , node_(this)       
{
  cell->add(this);
}
Term::Term(Instance* instance, const Term* modelTerm)
  : owner_(instance)
  , name_( modelTerm ? modelTerm->getName() : std::string() )
  , direction_( modelTerm ? modelTerm->getDirection() : Unknown )
  , type_(Internal)   
  , net_(NULL)
  , node_(this)       
{

  instance->add(this);
}
  Term::~Term () {
    if (getNet()) {
      net_=NULL;
    }
    this->isExternal() ? ((Cell*)owner_)->remove(this) : ((Instance*)owner_)->remove(this);

  }

  std::string  Term::toString    ( Type type ) {  
    switch (type) {
      case Term::Internal: return "Internal";
      case Term::External: return "External";
      default: return "Unknown";
    } 
}
 
  std::string  Term::toString    ( Term::Direction dir ) { 
      switch (dir) {
        case Term::In: return "In";
        case Term::Out: return "Out";
        case Term::Inout: return "Inout";
        case Term::Tristate: return "Tristate";
        case Term::Transcv: return "Transcv";
        case Term::Unknown: return "Unknown";
        default: return "Unknown";
} 
}

Term::Direction Term::toDirection(std::string str) {
    if (str == "In") return Term::In;
    if (str == "Out") return Term::Out;
    if (str == "Inout") return Term::Inout;
    if (str == "Tristate") return Term::Tristate;
    if (str == "Transcv") return Term::Transcv;
    return Term::Unknown;
}

Cell* Term::getOwnerCell () const {
    if ( type_ == Internal ) {
      Instance* inst = static_cast<Instance*>(owner_);
      return inst ? inst->getCell() : NULL;
    }
    if ( type_ == External ) {
      return static_cast<Cell*>(owner_);
    }
    return NULL;
  }

  void  Term::setNet       ( Net* net ) {
    if (net->getCell() !=   getOwnerCell() )
    {
      std::cerr << "[ERROR] Term  and net dont belong to the same cell" << std::endl;
      return;
    }
    net_ = net;
    net->add(&node_);
  }

  void  Term::setNet       ( const std::string& name ) {setNet( getOwnerCell()->getNet(name) ); }

  void  Term::setPosition  ( const Point& point ) { node_.setPosition(point); }

  void  Term::setPosition  ( int x, int y ) {node_.setPosition(Point(x,y)); }
  void  Term::toXml ( ostream& stream ) const
  {
    stream << indent << "<term name=\"" << name_ << "\""
           << " direction=\"" << toString(direction_) << "\""
           << " x=\"" << getPosition().getX() << "\""
           << " y=\"" << getPosition().getY() << "\""
           << "/>\n";
 
  }
  Term* Term::fromXml ( Cell* cell, xmlTextReaderPtr reader )
  {
    Term* term = NULL;

    string  Termname = xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"name" ));
    string  directionStr = xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"direction" ));
    Direction direction = Term::toDirection( directionStr );

    int x = 0;
    int y = 0;
    xmlGetIntAttribute( reader, "x", x );
    xmlGetIntAttribute( reader, "y", y );
    if (not Termname.empty() ){
      term = new Term( cell, Termname, direction );
      term->setPosition(x,y);
    }
    return term;
  }



