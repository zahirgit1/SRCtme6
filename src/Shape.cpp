#include "Shape.h"
#include "Box.h"
#include "Symbol.h"
#include "Cell.h"
#include "Term.h"
#include "XmlUtil.h"
#include "indentation.h"
#include <sstream>
#include <cstdlib>

using namespace std;

Shape::Shape(Symbol* owner) : owner_(owner) {
    owner_->add(this);
}
Shape::~Shape() {
    owner_->remove(this);
}

//
// BoxShape
//
BoxShape::BoxShape(Symbol* s, const Box& b)
    : Shape(s), box_(b) {}
BoxShape::BoxShape(Symbol* s, int x1, int y1, int x2, int y2)
    : Shape(s), box_(x1, y1, x2, y2) {}
BoxShape::~BoxShape() {}

Box BoxShape::getBoundingBox() const {
    return box_;
}

void BoxShape::toXml(std::ostream& stream) const {
    stream << indent++ << "<box x1=\"" << box_.getX1()
           << "\" y1=\"" << box_.getY1()
           << "\" x2=\"" << box_.getX2()
           << "\" y2=\"" << box_.getY2() << "\"/>\n";
    --indent;
}

//
// EllipseShape
//
EllipseShape::EllipseShape(Symbol* s, const Box& b)
    : Shape(s), box_(b) {}
EllipseShape::EllipseShape(Symbol* s, int x1, int y1, int x2, int y2)
    : Shape(s), box_(x1, y1, x2, y2) {}
EllipseShape::~EllipseShape() {}

Box EllipseShape::getBoundingBox() const {
    return box_;
}

void EllipseShape::toXml(std::ostream& stream) const {
    stream << indent++ << "<ellipse x1=\"" << box_.getX1()
           << "\" y1=\"" << box_.getY1()
           << "\" x2=\"" << box_.getX2()
           << "\" y2=\"" << box_.getY2() << "\"/>\n";
    --indent;
}

//
// Arcshape
//
Arcshape::Arcshape(Symbol* s, int x1, int y1, int x2, int y2, int start, int span)
    : Shape(s), box_(x1, y1, x2, y2), span_(span), start_(start) {}
Arcshape::~Arcshape() {}

Box Arcshape::getBoundingBox() const {
    return box_;
}

void Arcshape::toXml(std::ostream& stream) const {
    stream << indent++ << "<arc x1=\"" << box_.getX1()
           << "\" y1=\"" << box_.getY1()
           << "\" x2=\"" << box_.getX2()
           << "\" y2=\"" << box_.getY2()
           << "\" start=\"" << start_
           << "\" span=\"" << span_ << "\"/>\n";
    --indent;
}

//
// TermShape
//
TermShape::TermShape(Symbol* s, string name, int x, int y)
    : Shape(s), term_(NULL), x_(x), y_(y), align_(TopLeft)
{
    if (s) {
        Cell* c = s->getCell();
        if (c) term_ = c->getTerm(name);
    }
}
TermShape::~TermShape() {}

Box TermShape::getBoundingBox() const {
    return Box(x_, y_, x_, y_);
}

void TermShape::toXml(std::ostream& stream) const {
    string tname = term_ ? term_->getName() : string();
    stream << indent++ << "<term name=\"" << tname
           << "\" x=\"" << x_ << "\" y=\"" << y_ << "\"/>\n";
    --indent;
}
//fromXml
Shape* Shape::fromXml ( Symbol* owner, xmlTextReaderPtr reader )
{
// Factory-like method.
  const xmlChar* boxTag
    = xmlTextReaderConstString( reader, (const xmlChar*)"box" );
  const xmlChar* ellipseTag
    = xmlTextReaderConstString( reader, (const xmlChar*)"ellipse" );
  const xmlChar* arcTag
    = xmlTextReaderConstString( reader, (const xmlChar*)"arc" );
  const xmlChar* lineTag
    = xmlTextReaderConstString( reader, (const xmlChar*)"line" );
  const xmlChar* termTag
    = xmlTextReaderConstString( reader, (const xmlChar*)"term" );
  const xmlChar* nodeName
      = xmlTextReaderConstLocalName( reader );

  Shape* shape = NULL;
  if (boxTag == nodeName)
    shape = BoxShape::fromXml( owner, reader );
  if (ellipseTag == nodeName)
    shape = EllipseShape::fromXml( owner, reader );
  if (arcTag == nodeName)
    shape = ArcShape::fromXml( owner, reader );
  if (lineTag == nodeName)
    shape = LineShape::fromXml( owner, reader );
  if (termTag == nodeName)
    shape = TermShape::fromXml( owner, reader );

  if (shape == NULL)
    cerr << "[ERROR] Unknown or misplaced tag <" << nodeName << "> (line:"
         << xmlTextReaderGetParserLineNumber(reader) << ")." << endl;

  return shape;
}

Shape* BoxShape::fromXml(Symbol* owner, xmlTextReaderPtr reader) {
    int x1 = 0, y1 = 0, x2 = 0, y2 = 0;
    xmlGetIntAttribute(reader, "x1", x1);
    xmlGetIntAttribute(reader, "y1", y1);
    xmlGetIntAttribute(reader, "x2", x2);
    xmlGetIntAttribute(reader, "y2", y2);

    BoxShape* box = new BoxShape(owner, x1, y1, x2, y2);
    return box;
}
Shape* EllipseShape::fromXml(Symbol* owner, xmlTextReaderPtr reader) {
    int x1 = 0, y1 = 0, x2 = 0, y2 = 0;
    xmlGetIntAttribute(reader, "x1", x1);
    xmlGetIntAttribute(reader, "y1", y1);
    xmlGetIntAttribute(reader, "x2", x2);
    xmlGetIntAttribute(reader, "y2", y2);

    EllipseShape* e = new EllipseShape(owner, x1, y1, x2, y2);
    return e;
}
Shape* Arcshape::fromXml(Symbol* owner, xmlTextReaderPtr reader) {
    int x1 = 0, y1 = 0, x2 = 0, y2 = 0, start = 0, span = 0;
    xmlGetIntAttribute(reader, "x1", x1);
    xmlGetIntAttribute(reader, "y1", y1);
    xmlGetIntAttribute(reader, "x2", x2);
    xmlGetIntAttribute(reader, "y2", y2);
    xmlGetIntAttribute(reader, "start", start);
    xmlGetIntAttribute(reader, "span", span);

    Arcshape* a = new Arcshape(owner, x1, y1, x2, y2, start, span);
    return a;
}
Shape* TermShape::fromXml(Symbol* owner, xmlTextReaderPtr reader) {
    xmlChar* nameAttr = xmlTextReaderGetAttribute(reader, (const xmlChar*)"name");
    std::string name = xmlCharToString(nameAttr);
    int x = 0, y = 0;
    xmlGetIntAttribute(reader, "x", x);
    xmlGetIntAttribute(reader, "y", y);

    TermShape* t = new TermShape(owner, name, x, y);
    return t;
}