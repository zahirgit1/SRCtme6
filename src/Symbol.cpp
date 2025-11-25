#include "Symbol.h"
#include "Shape.h"
#include "Cell.h"
#include "Box.h"
#include "Point.h"
#include "XmlUtil.h"
#include "Indentation.h"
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
void Symbol::add(Shape* shape) {
  
    if (shape) {
        shapes_.push_back(shape);
    }
}

void Symbol::remove(Shape* shape) {
    for (vector<Shape*>::iterator it = shapes_.begin(); it != shapes_.end(); ++it) {
        if (*it == shape) {
            shapes_.erase(it);
        }
    }

}
void Symbol::toXml(std::ostream& stream) const {
    stream << indent++ << "<symbol>\n";
    for (std::vector<Shape*>::const_iterator it = shapes_.begin(); it != shapes_.end(); ++it) {
        if (*it) {
    (*it)->toXml(stream);
}
    }
    stream << --indent << "</symbol>\n";
}
Cell* Symbol::getCell () const
    { return owner_;  }
Box Symbol::getBoundingBox () const
{
    Box  box;
    for ( vector<Shape*>::const_iterator ishape=shapes_.begin() ; ishape != shapes_.end() ; ++ishape ) {
        box.merge( (*ishape)->getBoundingBox() );
    }
    return box; }
Point Symbol::getTermPosition(Term* term) const {
    for (vector<Shape*>::const_iterator ishape = shapes_.begin(); ishape != shapes_.end(); ++ishape) {
        TermShape* ts = dynamic_cast<TermShape*>(*ishape);
        if (ts != NULL && ts->getTerm() == term) {
            return Point(ts->getX(), ts->getY());
        }
    }
    return Point(0, 0);  // default if not found
}
TermShape* Symbol::getTermShape ( Term* term ) const
{
    for ( vector<Shape*>::const_iterator ishape=shapes_.begin() ; ishape != shapes_.end() ; ++ishape ) {
        TermShape* ts = dynamic_cast<TermShape*>(*ishape);
        if (ts != NULL && ts->getTerm() == term) {
            return ts;
        }
    }
    return NULL; }
Symbol* Symbol::fromXml(Cell* cell, xmlTextReaderPtr reader) {
    // reader is positioned on <symbol>
    Symbol* symbol = cell ? cell->getSymbol() : NULL;
    if (!symbol) return NULL;

    // Empty element <symbol/>
    if (xmlTextReaderIsEmptyElement(reader)) return symbol;

    while (xmlTextReaderRead(reader) == 1) {
        int nodeType = xmlTextReaderNodeType(reader);

        if (nodeType == XML_READER_TYPE_END_ELEMENT) {
            const xmlChar* lname = xmlTextReaderConstLocalName(reader);
            if (!xmlStrcmp(lname, (const xmlChar*)"symbol")) break; // end of symbol
            continue;
        }
        if (nodeType != XML_READER_TYPE_ELEMENT) continue;
         Shape::fromXml(symbol, reader);

    }

    return symbol;
}
 // namespace netlist