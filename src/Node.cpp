// -*- explicit-buffer-name: "Node.cpp<M1-MOBJ/4-5>" -*-

#include  <limits>
#include  "Node.h"
#include  "Term.h"
#include  "Net.h"
#include  "Instance.h"
#include  "Cell.h"
#include "XmlUtil.h"
namespace Netlist {

  using namespace std;


  const size_t  Node::noid = numeric_limits<size_t>::max();


  Node::Node ( Term* term, size_t id  )
    : id_      (id)
    , term_    (term)
    , position_()
  { }


  Node::~Node ()
  {
    if (getNet()) getNet()->remove( this );
  }


  inline Net* Node::getNet () const { return term_->getNet(); }
  bool Node::fromXml ( Net* net , xmlTextReaderPtr reader )
  {
    string instanceName = xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"instance" ) );
    string termName     = xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"term" ) );
    if ( termName.empty() ) return false;

    int idv = Node::noid;
    if ( xmlTextReaderGetAttribute( reader, (const xmlChar*)"id" ) != NULL )
       xmlGetIntAttribute( reader, "id", idv );

    // connect the term (either on an instance or on the cell) to the net
    if ( not instanceName.empty() ) {
      Instance* instance = net->getCell()->getInstance( instanceName );
      if ( not instance ) return false;
      // ask the instance to connect its term to the net
      instance->connect( termName, net );

      // update node id if present
      Term* term = instance->getTerm( termName );
      if ( not term ) return false;
      Node* node = term->getNode();
      node->setId( idv );

      return true;
    }
    else {
      Cell* cell = net->getCell();
      Term* term = cell->getTerm( termName );
      if ( not term ) return false;
      // connect the cell terminal to the net
      cell->connect( termName, net );

      // update node id if present
      Node* node = term->getNode();
       node->setId( idv );

      return true;
    }
  }


// Node::toXml() à écrire ici.


}  // Netlist namespace.
