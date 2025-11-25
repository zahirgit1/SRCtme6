#ifndef NETLIST_SHAPE_H
#define NETLIST_SHAPE_H

#include <string>
#include <ostream>
#include <libxml/xmlreader.h> // for xmlTextReaderPtr

class Box;
class Term;
class Symbol;

class Shape {
    public :
        Shape ( Symbol * );
        virtual ~ Shape ();
        inline Symbol * getSymbol () const ;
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

class Arcshape : public Shape {
    public :
        Arcshape ( Symbol* , int x1 , int y1 , int x2 , int y2 , int start, int span );
        ~ Arcshape ();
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

        TermShape ( Symbol* , std::string name , int x , int y );
        ~TermShape ();
        Box getBoundingBox () const ;
        void toXml ( std::ostream& stream ) const ;
        inline Term * getTerm () const ;
        inline int getX () const{ return x_ ; } ;
        inline int getY () const { return y_ ; }

        static Shape* fromXml( Symbol* owner, xmlTextReaderPtr reader );

    private :
        Term * term_ ;
        int x_ , y_ ;
        NameAlign align_ ;

};

        inline Symbol* Shape::getSymbol () const { return owner_ ; }
        inline Term* TermShape::getTerm () const { return term_ ; }

#endif // NETLIST_SHAPE_H