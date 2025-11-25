#include "Shape.h"
#include "Box.h"
#include "Symbol.h"
#include "Cell.h"
#include "Term.h"
#include "XmlUtil.h"
#include <sstream>
#include <cstdlib>
using namespace Netlist;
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

void BoxShape::toXml(ostream& stream) const {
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

void EllipseShape::toXml(ostream& stream) const {
    stream << indent++ << "<ellipse x1=\"" << box_.getX1()
           << "\" y1=\"" << box_.getY1()
           << "\" x2=\"" << box_.getX2()
           << "\" y2=\"" << box_.getY2() << "\"/>\n";
    --indent;
}

//
// ArcShape
//
ArcShape::ArcShape(Symbol* s, int x1, int y1, int x2, int y2, int start, int span)
    : Shape(s), box_(x1, y1, x2, y2), span_(span), start_(start) {}
ArcShape::~ArcShape() {}

Box ArcShape::getBoundingBox() const {
    return box_;
}

void ArcShape::toXml(ostream& stream) const {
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
TermShape::TermShape(Symbol* s, string name, int x, int y, NameAlign align)
    : Shape(s), term_(NULL), x_(x), y_(y), align_(align)
{
        Cell* cell = s->getCell();
        if (cell) term_ = cell->getTerm(name);
}
TermShape::~TermShape() {}

Box TermShape::getBoundingBox() const {
    return Box(x_, y_, x_, y_);
}
TermShape::NameAlign TermShape::stringToAlign(const string& norm) {

    if (norm == "top_left" || norm == "topleft")        return TermShape::TopLeft;
    if (norm == "top_right" || norm == "topright")      return TermShape::TopRight;
    if (norm == "bottom_left" || norm == "bottomleft")  return TermShape::BottomLeft;
    if (norm == "bottom_right" || norm == "bottomright")return TermShape::BottomRight;
    return TermShape::TopLeft;
}

void TermShape::toXml(ostream& stream) const {
    string tname = term_ ? term_->getName() : string();
    const char* alignStr = "top_left";
    switch (align_) {
      case TopLeft:     alignStr = "top_left";     break;
      case TopRight:    alignStr = "top_right";    break;
      case BottomLeft:  alignStr = "bottom_left";  break;
      case BottomRight: alignStr = "bottom_right"; break;
    }
    stream << indent++ << "<term name=\"" << tname
           << "\" x1=\"" << x_ << "\" y1=\"" << y_
           << "\" align=\"" << alignStr << "\"/>\n";
    --indent;
}
//
// LineShape
//
LineShape::LineShape(Symbol* s, int x1, int y1, int x2, int y2)
    : Shape(s), x1_(x1), y1_(y1), x2_(x2), y2_(y2) {}
LineShape::~LineShape() {}
void LineShape::toXml(ostream& stream) const {
    stream << indent++ << "<line x1=\"" << x1_
           << "\" y1=\"" << y1_
           << "\" x2=\"" << x2_
           << "\" y2=\"" << y2_ << "\"/>\n";
    --indent;
}
Box LineShape::getBoundingBox() const {
    int bx1 = min(x1_, x2_);
    int by1 = min(y1_, y2_);
    int bx2 = max(x1_, x2_);
    int by2 = max(y1_, y2_);
    return Box(bx1, by1, bx2, by2);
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
Shape* ArcShape::fromXml(Symbol* owner, xmlTextReaderPtr reader) {
    int x1 = 0, y1 = 0, x2 = 0, y2 = 0, start = 0, span = 0;
    xmlGetIntAttribute(reader, "x1", x1);
    xmlGetIntAttribute(reader, "y1", y1);
    xmlGetIntAttribute(reader, "x2", x2);
    xmlGetIntAttribute(reader, "y2", y2);
    xmlGetIntAttribute(reader, "start", start);
    xmlGetIntAttribute(reader, "span", span);

    ArcShape* a = new ArcShape(owner, x1, y1, x2, y2, start, span);
    return a;
}
Shape* TermShape::fromXml(Symbol* owner, xmlTextReaderPtr reader) {
    xmlChar* nameAttr = xmlTextReaderGetAttribute(reader, (const xmlChar*)"name");
    string name = xmlCharToString(nameAttr);
    int x = 0, y = 0;
    xmlGetIntAttribute(reader, "x1", x);
    xmlGetIntAttribute(reader, "y1", y);
    xmlChar* aAttr = xmlTextReaderGetAttribute(reader, (const xmlChar*)"align");
    string align_str = xmlCharToString(aAttr);
    TermShape::NameAlign align = TermShape::stringToAlign(align_str);

    TermShape* t = new TermShape(owner, name, x, y, align);
    return t;
}
Shape* LineShape::fromXml(Symbol* owner, xmlTextReaderPtr reader) {
    int x1 = 0, y1 = 0, x2 = 0, y2 = 0;
    xmlGetIntAttribute(reader, "x1", x1);
    xmlGetIntAttribute(reader, "y1", y1);
    xmlGetIntAttribute(reader, "x2", x2);
    xmlGetIntAttribute(reader, "y2", y2);

    LineShape* l = new LineShape(owner, x1, y1, x2, y2);
    return l;
}