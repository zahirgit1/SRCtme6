
#ifndef NETLIST_TERM_H
#define NETLIST_TERM_H

#include <string>
#include "Indentation.h"
#include "Node.h"
#include  <libxml/xmlreader.h>
namespace Netlist {

  class Net;
  class Cell;
  class Point;
  class Instance;

  class Term {
    public:
      enum Type      { Internal=1, External=2 };
      enum Direction { In=1, Out=2, Inout=3, Tristate=4, Transcv=5, Unknown=6 };

      Term ( Cell*    , const std::string& name, Direction );
      Term ( Instance*, const Term* modelTerm );
      ~Term ();
      static std::string  toString    ( Type );
      static std::string  toString    ( Direction );
      static Direction    toDirection ( std::string );

      inline bool               isInternal   () const;
      inline bool               isExternal   () const;
      inline const std::string& getName      () const;
      inline NodeTerm*              getNode      ();
      inline Net*               getNet       () const;
      inline Cell*              getCell      () const;
             Cell*              getOwnerCell () const;
      inline Instance*          getInstance  () const;
      inline Direction          getDirection () const;
      inline Point              getPosition  () const;
      inline Type               getType      () const;
      static Term*              fromXml      ( Cell* , xmlTextReaderPtr );
      void                      toXml        ( std::ostream&  ) const;
              void  setNet       ( Net* );
              void  setNet       ( const std::string& );
       inline void  setDirection ( Direction );
              void  setPosition  ( const Point& );
              void  setPosition  ( int x, int y );
    private:
      void*         owner_;
      std::string   name_;
      Direction     direction_;
      Type          type_;
      Net*          net_;
      NodeTerm          node_;
  };
  inline bool               Term::isInternal   () const { return type_ == Internal; }
  inline bool               Term::isExternal   () const { return type_ == External; }
  inline const std::string& Term::getName      () const { return name_; }
  inline NodeTerm*          Term::getNode      () { return &node_; }
  inline Net*               Term::getNet       () const { return net_; }
  inline Cell*              Term::getCell      () const { return (type_ == External) ? static_cast<Cell*>(owner_) : NULL; }
  inline Instance*          Term::getInstance  () const { return (type_ == Internal) ? static_cast<Instance*>(owner_) : NULL; }
  inline Term::Direction    Term::getDirection () const { return direction_; }
  inline Point              Term::getPosition  () const { return node_.getPosition(); }
  inline Term::Type         Term::getType      () const { return type_; }
  inline void               Term::setDirection ( Direction dir ) { direction_ = dir;}    
}


#endif
