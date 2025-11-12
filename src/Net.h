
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

      void  add    ( Node* );
      bool  remove ( Node* );

    private:
      Cell*               owner_;
      std::string         name_;
      unsigned int        id_;
      Term::Type          type_;
      std::vector<Node*>  nodes_;
  };

}


#endif
