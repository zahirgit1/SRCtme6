#include <QMenu>
#include <QAction>
#include <QMenuBar>
#include <QWidget>
#include "CellViewer.h"
using namespace Netlist;
    CellViewer :: CellViewer ( QWidget * parent )
        : QMainWindow (parent)
        , cellWidget_ (NULL)
        , saveCellDialog_ (NULL)
        , openCellDialog_ (NULL)
    {
        cellWidget_= new CellWidget ();
        saveCellDialog_= new SaveCellDialog (this);
        openCellDialog_ = new OpenCellDialog(this);

        setCentralWidget (cellWidget_);
        // ...
        // ...
        QMenu* fileMenu = menuBar () -> addMenu ("&File");
        QAction* action = new QAction ( "&Save As " , this );
        action -> setStatusTip ( "Save to disk (rename) the Cell" );
        action -> setShortcut ( QKeySequence ("CTRL+S "));
        action -> setVisible (true);
        fileMenu -> addAction (action);
        connect ( action , SIGNAL(triggered()) , this , SLOT(saveCell()));
        action = new QAction ( "&Quit" , this );
        action -> setStatusTip ( "Exit the Netlist Viewer" );
        action -> setShortcut (QKeySequence ("CTRL + Q"));
        action -> setVisible ( true );
        fileMenu -> addAction ( action );
        connect ( action , SIGNAL (triggered()) ,this ,SLOT(close())); 
    }

    CellViewer :: ~ CellViewer ()
    {
        delete cellWidget_;
        delete saveCellDialog_;
        delete openCellDialog_;
    }
    Cell* CellViewer :: getCell () const
    {
        return cellWidget_ -> getCell ();
    }
    void CellViewer :: setCell ( Cell* cell )
    {
        cellWidget_ -> setCell ( cell );
    }

    void CellViewer::openCell(){ //TME9/10 Else à faire
        std::string name = openCellDialog_->run();

        if(name.empty()) return;
        Cell* cell = Cell::find(name);

        if(cell == NULL){
            cell = Cell::load(name);
            if(cell == NULL){
                std::cerr << "Cell pas trouvé" << std::endl;
            }
        }
    }
    void CellViewer::saveCell (){
        Cell* cell = getCell();
        if (cell == NULL) 
            return ;
        QString cellName = cell->getName().c_str();

        if(saveCellDialog_->run(cellName)) {
            cell->setName(cellName.toStdString());
            cell->save   (cellName.toStdString());
        }
    }
