
#include<string>
#include "Net.h"
#include "Term.h"
#include "Instance.h"
#include "Cell.h"
//#pragma once
namespace Netlist{
    
  Net::Net(Cell* cell, const std::string& name, Term::Type type)
    :owner_(cell)
    ,name_(name)
    ,id_(cell->newNetId())
    ,type_(type)
    ,nodes_()
   {
    cell->add(this);
   }

  Net::~Net() {
    for(std::vector<Node*>::iterator it = nodes_.begin(); it != nodes_.end(); ++it)
    {
        Node* node = *it;
        this->remove(node);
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

  bool    Net::remove (Node* node) { 
    size_t id= node->getId();
    if (id >= nodes_.size() || nodes_[id] == NULL) return false;
    nodes_[id] = NULL;
    return true;
   }

}

