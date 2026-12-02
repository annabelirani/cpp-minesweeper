/*
 * Author: Annabel Irani 
 * Desc: This is the header file for my grid class for a minesweepers game
 * Date: Tuesday Feb 6
 */

#ifndef GRID_H
#define GRID_H

#include <QWidget>
#include <QGridLayout>
#include <QVector>
#include "button.h"
// constructor
class GridExample : public QWidget {
	Q_OBJECT

// the public class should include only the constructor
public:
	GridExample(QWidget *parent = nullptr);

// all private methods
private:
	void initUI();
	void mineSetUp();
	void restartGame();
	int checkSurroundingCells(int row, int col);
	void clearZeroAdjacentButtons(int row, int col);
	


private slots:
	void buttonClicked();
	void buttonRightClicked();

private:
	QGridLayout *gridLayout;
	int numTillWin;
};
#endif
