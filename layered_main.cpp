#include "layered_editor.h"
#include <QApplication>
#include <QStyleFactory>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    // Set application properties
    app.setApplicationName("Layered PhotoShop Editor");
    app.setApplicationVersion("2.0");
    app.setOrganizationName("PhotoShop Editor");
    
    // Set modern style
    app.setStyle(QStyleFactory::create("Fusion"));
    
    // Create and show the main window
    LayeredEditor editor;
    editor.show();
    
    return app.exec();
}
