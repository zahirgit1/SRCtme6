
#include<string>
#include "Net.h"
#include "Term.h"
#include "Line.h"
#include "Instance.h"
#include "Cell.h"
#include <vector>
#include "XmlUtil.h"
#include <string>
//#pragma once
using namespace std;
namespace Netlist{
    
  Net::Net(Cell* cell, const std::string& name, Term::Type type)
    :owner_(cell)
    ,name_(name)
    ,id_(cell->newNetId())
    ,type_(type)
    ,nodes_()
    ,lines_()
   {
    cell->add(this);
   }

  Net::~Net() {
    for(std::vector<Node*>::iterator it = nodes_.begin(); it != nodes_.end(); ++it)
    {
        Node* node = *it;
        this->remove(node);
    }
        for(std::vector<Line*>::iterator il = lines_.begin(); il != lines_.end(); ++il)
    {
        Line* line = *il;
        this->remove(line);
    }
    owner_->remove(this);

  }


  Cell* Net::getCell() const {return owner_;}

  const std::string& Net::getName () const {  return name_; }
  Node* Net::getNode ( size_t id) const {   
    if (id >= nodes_.size()) return NULL;
    return nodes_[id]; }
  unsigned int Net::getId () const {return id_;}

  Term::Type Net::getType () const {return type_; }

  const std::vector<Node*>& Net::getNodes() const { return nodes_; }

  size_t  Net::getFreeNodeId () const { 
    for ( size_t i = 0; i < nodes_.size(); ++i ) {
      if ( nodes_[i] == NULL ) return i;
    }
    return nodes_.size();
    } 


void Net::add(Node* node) {
  if (!node) return; // protege contre les pointeurs nuls

  size_t id = node->getId();
  if (id == Node::noid) {
    // mettre dans la premiere case vide
    size_t freeId = getFreeNodeId();
    if (freeId == nodes_.size()) {
      nodes_.push_back(node);
      node->setId(freeId);
    } else {
      nodes_[freeId] = node;
    }
    //node->setId(freeId);
  } else {
    // enlargir le vecteur si necessaire
    if (id >= nodes_.size()) nodes_.resize(id + 1, NULL);
    nodes_[id] = node;
  }
}
void Net::add(Line* line) {
    if (line) {
        lines_.push_back(line);
    }
   }

bool    Net::remove (Node* node) { 
  size_t id= node->getId();
  if (id >= nodes_.size() || nodes_[id] == NULL) return false;
  nodes_[id] = NULL;
  return true;
  }
bool    Net::remove (Line* line)  
  {
  if (line) {
    for ( vector<Line*>::iterator il = lines_.begin()
        ; il != lines_.end() ; ++il ) {
      if (*il == line) {
        lines_.erase( il );
        return true;
      }
    }
  }
  return false;
  }
  void Net::toXml ( std::ostream& stream ) const {
    stream << indent++ << "<net name=\"" << name_ << "\" type=\""
           << (type_ == Term::Internal ? "Internal" : "External") << "\">\n";
    for ( vector<Node*>::const_iterator inode=nodes_.begin() ; inode != nodes_.end() ; ++inode) {
      Node* node = *inode;
      if (node) node->toXml( stream );
    }
    for ( vector<Line*>::const_iterator iline=lines_.begin() ; iline != lines_.end() ; ++iline) {
      Line* line = *iline;
      if (line) line->toXml( stream );
    }
    stream << --indent << "</net>\n";
  }
 Net* Net::fromXml ( Cell* cell , xmlTextReaderPtr reader )
{
  const xmlChar* netTag  = xmlTextReaderConstString( reader, (const xmlChar*)"net" );
  const xmlChar* nodeTag = xmlTextReaderConstString( reader, (const xmlChar*)"node" ); 
  const xmlChar* lineTag = xmlTextReaderConstString( reader, (const xmlChar*)"line" );  
  Net* net = NULL;

  // Get net attributes
  std::string netName = xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"name" ) );
  std::string typeStr = xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"type" ) );
  Term::Type type = Term::External;
  if (typeStr == "Internal") type = Term::Internal;
          
  if (not netName.empty()) {
    net = new Net(cell, netName, type);
  }

  // Process nodes until we hit the end of this net
  while ( true ) {
    int status = xmlTextReaderRead(reader);
    if (status != 1) break;

    const xmlChar* nodeName = xmlTextReaderConstLocalName( reader );
    
    // Check for end of net
    if ((nodeName == netTag) && (xmlTextReaderNodeType(reader) == XML_READER_TYPE_END_ELEMENT)) {
      break;
    }

    // Process node elements
    if ((nodeName == nodeTag) && (xmlTextReaderNodeType(reader) == XML_READER_TYPE_ELEMENT)) {
      Node::fromXml(net, reader);
    } else if ((nodeName == lineTag) && (xmlTextReaderNodeType(reader) == XML_READER_TYPE_ELEMENT)) {
      Line::fromXml(net, reader);
    }
  }

  return net;
}
}

