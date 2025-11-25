
#include<string>
#include "Instance.h"
#include "Cell.h"
#include "Term.h"
#include <cstdlib>
#include  <libxml/xmlreader.h>
#include "XmlUtil.h"

namespace Netlist{
using namespace std;
  Instance::Instance ( Cell* owner, Cell* model, const std::string& name ):
  owner_(owner),
  masterCell_(model),
  name_(name),
  terms_(),
  position_()
  {
    const std::vector<Term*> terms = model->getTerms();  
    for (std::vector<Term*>::const_iterator it = terms.begin(); it != terms.end(); ++it)
    {
        new Term(this,*it);
    }
        owner->add(this);
  }
  Instance::~Instance () {
    while ( not terms_    .empty() ) delete *terms_    .begin();
    owner_->remove(this);
  }

  const std::string& Instance::getName () const {  return name_; }
  
  Cell* Instance::getMasterCell () const { return masterCell_; }
  
  Cell* Instance::getCell () const {return  owner_;}
  
  const std::vector<Term*>& Instance::getTerms () const {  return terms_; }
  
  Term* Instance::getTerm (const std::string& name) const {     
    for ( vector<Term*>::const_iterator iterm=terms_.begin() ; iterm != terms_.end() ; ++iterm ) {
      if ((*iterm)->getName() == name)  return *iterm;
    }
    return NULL; }
  
  Point Instance::getPosition () const { return position_; }

  bool Instance::connect(const std::string& name, Net* net) {    
    Term* term = getTerm( name );
    if (term == NULL) return false;
    term->setNet( net );
    return true; }

  void Instance::add(Term* term) {
    if (getTerm(term->getName())) {
      cerr << "[ERROR] Attemp to add duplicated terminal <" << term->getName() << ">." << endl;
      exit( 1 );
    }
    terms_.push_back( term );
  }
  void Instance::remove(Term* term) {
    for ( vector<Term*>::iterator iterm=terms_.begin() ; iterm != terms_.end() ; ++iterm ) {
      if (*iterm == term){
        terms_.erase( iterm );
        return;
      }
    }
  }
  void Instance::setPosition(const Point& point) {position_ = point;
  for ( vector<Term*>::iterator iterm=terms_.begin() ; iterm != terms_.end() ; ++iterm ) {
      (*iterm)->setPosition((*iterm)->getPosition().translate(point));
    }
  }
  void Instance::setPosition(int x, int y) {position_ = Point(x,y);
  for ( vector<Term*>::iterator iterm=terms_.begin() ; iterm != terms_.end() ; ++iterm ) {
      (*iterm)->setPosition(((*iterm)->getPosition()).translate(x,y));
    }
  }
  void Instance::toXml ( ostream& stream ) const {
    stream << indent << "<instance"
           << " name=\"" << name_ << "\""
           << " mastercell=\"" << masterCell_->getName() << "\""
           << " x=\"" << position_.getX() << "\""
           << " y=\"" << position_.getY() << "\""
           << ">\n";
  }
  Instance* Instance::fromXml ( Cell* cell, xmlTextReaderPtr reader ) {
    Instance* instance = NULL;
    string instName = xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"name" ) );
    string masterCellName = xmlCharToString( xmlTextReaderGetAttribute( reader, (const xmlChar*)"mastercell" ) );
    int x = 0;
    int y = 0;
    xmlGetIntAttribute( reader, "x", x );
    xmlGetIntAttribute( reader, "y", y );
    Cell* masterCell = Cell::find( masterCellName );
    if (masterCell != NULL) {
      instance = new Instance( cell, masterCell, instName );
      instance->setPosition( x, y );
    } 
    return instance;
  }

}
