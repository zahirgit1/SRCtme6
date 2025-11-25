#ifndef NETLIST_SHAPE_H
#define NETLIST_SHAPE_H

#include "Box.h"
#include <string>
#include <ostream>
#include <libxml/xmlreader.h>

namespace Netlist {

  class Term;
  class Symbol;

  class Shape {
      public :
          Shape ( Symbol * );
          virtual ~ Shape ();
          inline Symbol * getSymbol () const { return owner_ ; };
          virtual void toXml ( std::ostream& stream ) const = 0;
          virtual Box getBoundingBox () const = 0;

          static Shape* fromXml( Symbol* owner, xmlTextReaderPtr reader );

      private :
          Symbol* owner_ ;
  };

  class BoxShape : public Shape {
      public :
          BoxShape ( Symbol* ,const Box& );
          BoxShape ( Symbol* ,int x1 , int y1 , int x2 , int y2 );
          ~ BoxShape ();
          Box getBoundingBox () const ;
          void toXml ( std::ostream& stream ) const ;

          static Shape* fromXml( Symbol* owner, xmlTextReaderPtr reader );

      private :
          Box box_ ;
  };

  class EllipseShape : public Shape {
      public :
          EllipseShape ( Symbol* ,const Box&  );
          EllipseShape ( Symbol* ,int x1 , int y1 , int x2 , int y2 );
          ~ EllipseShape ();
          Box getBoundingBox () const ;
          void toXml ( std::ostream& stream ) const ;

          static Shape* fromXml( Symbol* owner, xmlTextReaderPtr reader );

      private :
          Box box_ ;
  };

  class ArcShape : public Shape {
      public :
          ArcShape ( Symbol* , int x1 , int y1 , int x2 , int y2 , int start, int span );
          ~ ArcShape ();
          Box getBoundingBox () const ;
          void toXml ( std::ostream& stream ) const ;

          static Shape* fromXml( Symbol* owner, xmlTextReaderPtr reader );

      private :
          Box box_ ;
          int span_ , start_ ;
  };

  class TermShape : public Shape {
      public :
          enum NameAlign { TopLeft=1, TopRight, BottomLeft, BottomRight };

          TermShape ( Symbol* , std::string name , int x , int y , NameAlign align = TopLeft );
          ~TermShape ();
          Box getBoundingBox () const ;
          void toXml ( std::ostream& stream ) const ;
          inline Term * getTerm () const{ return term_ ; } ;
          inline int getX () const{ return x_ ; } ;
          inline int getY () const { return y_ ; };

          static Shape* fromXml( Symbol* owner, xmlTextReaderPtr reader );
          static NameAlign stringToAlign( const std::string& s );
      private :
          Term * term_ ;
          int x_ , y_ ;
          NameAlign align_ ;

  };

  class LineShape : public Shape {
      public :        
          LineShape ( Symbol* , int x1 , int y1 , int x2 , int y2 );
          ~ LineShape ();
          inline int getX1 () const{ return x1_ ; } ;
          inline int getX2 () const{ return x2_ ; } ;
          inline int getY1 () const{ return y1_ ; } ;
          inline int getY2 () const{ return y2_ ; } ;
          Box getBoundingBox () const ;
          void toXml ( std::ostream& stream ) const ;
          static Shape* fromXml( Symbol* owner, xmlTextReaderPtr reader );
      private :
          int x1_, y1_, x2_, y2_;
  };

}  // namespace Netlist

#endif // NETLIST_SHAPE_H