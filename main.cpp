/*
 * Author: Annabel Irani
 * Description: This is the main file for my minesweepers game
 */

#include <QApplication>
#include "grid.h"

int main(int argc, char *argv[]) {
	
	QApplication app(argc, argv);
	GridExample window;
	window.show();

	return app.exec();
}


