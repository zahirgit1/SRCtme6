
#ifndef NETLIST_INSTANCE_H
#define NETLIST_INSTANCE_H

#include <string>
#include <vector>
#include "Indentation.h"
#include "Point.h"
#include  <libxml/xmlreader.h>

namespace Netlist {

  class Cell;
  class Term;
  class Point;
  class Net;

  class Instance{
    public:
      Instance      ( Cell* owner, Cell* model, const std::string& );
      ~Instance      ();

      const std::string&        getName       () const;
      Cell*                     getMasterCell () const;
      Cell*                     getCell       () const;
      const std::vector<Term*>& getTerms      () const;
      Term*                     getTerm       ( const std::string& ) const;
      Point                     getPosition   () const;
      

      bool  connect       ( const std::string&, Net* );
      static Instance*              fromXml      ( Cell* , xmlTextReaderPtr );
      void  toXml         ( std::ostream& ) const;
      void  add           ( Term* );
      void  remove        ( Term* );
      void  setPosition   ( const Point& );
      void  setPosition   ( int x, int y );

    private:
      Cell*               owner_;
      Cell*               masterCell_;
      std::string         name_;
      std::vector<Term*>  terms_;
      Point               position_;

  };

}


#endif
