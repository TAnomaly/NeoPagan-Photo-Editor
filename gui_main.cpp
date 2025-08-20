#include "gui_editor.h"
#include <QApplication>
#include <QStyleFactory>

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);
    
    // Set application properties
    app.setApplicationName("PhotoShop Editor");
    app.setApplicationVersion("1.0");
    app.setOrganizationName("PhotoShop Editor");
    
    // Set modern style
    app.setStyle(QStyleFactory::create("Fusion"));
    
    // Create and show the main window
    GUIEditor editor;
    editor.show();
    
    return app.exec();
}
