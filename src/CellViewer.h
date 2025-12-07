#ifndef NETLIST_CELL_VIEWER_H
#define NETLIST_CELL_VIEWER_H

#include <QMainWindow>
#include "Cell.h"
#include "CellWidget.h"
#include "CellsLib.h"
#include "InstancesModel.h"
#include "InstancesWidget.h"
#include "SaveCellDialog.h"
#include "OpenCellDialog.h"

namespace Netlist {
class CellViewer : public QMainWindow {
    Q_OBJECT;
  public:
                      CellViewer          ( QWidget* parent=NULL );
    virtual          ~CellViewer          ();
            Cell*     getCell             () const;
    inline  CellsLib* getCellsLib         ();  // TME9+.
  public slots:
            void      setCell             ( Cell* );
            void      saveCell            ();
            void      openCell            ();
            void      showCellsLib        ();  // TME9+.
            void      showInstancesWidget ();  // TME9+.
  signals:
            void cellLoaded(); //généré par moc : emetteur
  private:
    CellWidget*      cellWidget_;
    CellsLib*        cellsLib_;         // TME9+.
    InstancesWidget* instancesWidget_;  // TME9+.
    SaveCellDialog*  saveCellDialog_;
    OpenCellDialog*  openCellDialog_;
};
}  // namespace Netlist
#endif // NETLIST_CELL_VIEWER_H // NETLIST_CELL_VIEWER_H