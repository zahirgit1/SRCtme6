
#ifndef NETLIST_NET_H
#define NETLIST_NET_H

#include <string>
#include <vector>
#include "Indentation.h"
#include "Term.h"
#include  <libxml/xmlreader.h>

namespace Netlist {

  class Cell;
  class Term;
  class Line;
  class Node;

  class Net{
    public:
      Net     ( Cell*, const std::string&, Term::Type );
      ~Net     ();

      Cell*                     getCell       () const;
      const std::string&        getName       () const;
      unsigned int              getId         () const;
      Term::Type                getType       () const;
      Node*                     getNode       ( size_t ) const;
      const std::vector<Node*>& getNodes      () const;
      size_t                    getFreeNodeId () const;
      static Net*               fromXml       ( Cell* , xmlTextReaderPtr );
      inline std::vector<Line*>       getLines       () const;
      void                      toXml         ( std::ostream& ) const ;

      void  add    ( Node* );
      void  add    ( Line* );
      bool  remove ( Node* );
      bool  remove ( Line* );

    private:
      
      Cell*               owner_;
      std::string         name_;
      unsigned int        id_;
      Term::Type          type_;
      std::vector<Node*>  nodes_;
      std::vector<Line*>  lines_;
  };
  inline std::vector<Line*>  Net::getLines () const { return lines_; }
}


#endif
