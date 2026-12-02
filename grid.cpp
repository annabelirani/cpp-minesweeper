/*
 * Author: Annabel Irani
 * Description: this is the game logic's main code. This file will handle the game as it goes on
 * Date: Feb 6, 2024
 */
#include <QApplication>
#include <QWidget>
#include <QPushButton>
#include <QGridLayout>
#include <QLayout>
#include <QDebug>
#include <iostream>
#include <QIcon>
#include <ctime>
#include <QMessageBox>
#include <QVector>
#include <QLabel>
#include <QTimer>
#include "button.h"
#include "grid.h"

/*
 * constructor 
 * Param: the parent widget, and the global variable, numTillWin which is 381, (30*16)-99
 * Description: The constructor will call initUI() and begin the game
 */
GridExample::GridExample(QWidget *parent) : QWidget(parent), numTillWin(381){
	initUI();
}

/*
 *initUI()
 * param: void
 * description: This function will initialize the grid layout and create the minesweepers board
 * return: void
 */
void GridExample::initUI() {
   	// initializing grid layout
   	gridLayout = new QGridLayout(this);
	gridLayout->setSpacing(0);
	
	// creating the 480 buttons
        for (int i = 0; i < 15; ++i) {
        	for (int j = 0; j < 29; ++j){
                	button *button1 = new button(i, j, this);
			button1->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
			button1->setFixedSize(30,30);
			gridLayout->addWidget(button1, i, j);
                	// setting up the buttons for left and right clicks
			connect(button1, &button::clicked, this, &GridExample::buttonClicked);
            		connect(button1, &button::rightClicked, this, &GridExample::buttonRightClicked);
           	}
	}
        
	// setting layout
        setLayout(gridLayout);
        setGeometry(300, 300, 400, 400);
        setWindowTitle("Minesweeper");
	// calling mineSetUp() to set the mines 
    	mineSetUp();	
}
/*
 * mineSetUp()
 * param: void
 * description: takes the grid layout and randomly choose 99 buttons to set as mines. 
 * return: void
 */
void GridExample::mineSetUp(){
	std::srand(std::time(0));
	int numBombs = 99;

	QVector<button*> bombButtons;

	QGridLayout *gridLayout = qobject_cast<QGridLayout *>(layout());
	// initially setting all buttons as false and setting their adjacent counts to 0. This is because when a game is restarted from another game, we need to clear the layout
	for (int i = 0; i < gridLayout->rowCount();++i){
		for (int j = 0; j < gridLayout->columnCount();++j){
			button *buttonTemp = qobject_cast<button*>(gridLayout->itemAtPosition(i, j)->widget());
			if (buttonTemp) {
				buttonTemp->setIsBomb(false);
				buttonTemp->setAdjacentBombCount(0);
			}
		}
	}
	// will then go through and randomly place 99 mines
	for (int i = 0; i < numBombs; ++i){
		int randRow = std::rand() %15;
		int randCol = std::rand()%29;

		button *button1 = qobject_cast<button*>(gridLayout->itemAtPosition(randRow, randCol)->widget());
		if (button1 && !button1->isBomb()){
			button1->setIsBomb(true);
			bombButtons.append(button1);
			
		}else{
			--i;
		}
	}

	// will then iterate through every button and call set adjacent mine count on each cell
	for (int i = 0; i < gridLayout->rowCount(); ++i){
		for (int j = 0; j < gridLayout->columnCount(); ++j){
			button *button1 = qobject_cast<button*>(gridLayout->itemAtPosition(i, j)->widget());
			
			if (button1){
				
				button1->setAdjacentBombCount(checkSurroundingCells(i, j));
			}
		}
	}

}
/*
 * restartGame()
 * param: void
 * description: resets the game from within another game when the player dies
 * return: void
 * WARNING: This function does work however it takes some time to work
 */

void GridExample::restartGame(){
	QLayout *existingLayout = layout();
	
	// sets a little message to update our player so they know that the game is indeed working
	QString msg = "Resetting this game will begin after you press okay. Please be patient, the process may take up to 10-20 seconds.";
	QMessageBox::information(this, "Resetting", msg);
	
	// clearing the existing layout
	if (existingLayout){
		while (QLayoutItem *item = existingLayout->takeAt(0)){
			if (QWidget *widget = item->widget())
				widget->setParent(nullptr);
			delete item;
		}
		delete existingLayout;
	}
	
	// calling initUI() to set up the initial UI
	initUI();
	this->numTillWin = 381;
	// resets the buttons to default
	QGridLayout *gridLayout = qobject_cast<QGridLayout *>(this->layout());
	for (int i = 0; i < gridLayout->rowCount(); ++i){
		for (int j = 0; j < gridLayout->columnCount(); ++j){
			button *button1 = qobject_cast<button*>(gridLayout->itemAtPosition(i, j)->widget());
			if (button1){
				button1->setIcon(QIcon());
				button1->setText("");
				
			}
		}
	}

}

/*
 * checkSurroundingCells()
 * param: int row, location of button in rows, int col, location of button in the columns
 * description: this is the function that is used to check a buttons lucky number. the number of mines in the surrounding 8 cells
 * return: int, the number of mines in the surrounding 8 buttons of a button
 */
int GridExample::checkSurroundingCells(int row, int col){

	
	int numBombsInArea = 0;
	// for loop to iterate through the 7 surrounding cells
	for (int i = row - 1; i <= row + 1; ++i){
		for (int j = col - 1; j <= col + 1; ++j){
			if (i >= 0 && i < gridLayout->rowCount() && j >= 0 && j < gridLayout->columnCount()){
				
				button *button1 = qobject_cast<button*>(gridLayout->itemAtPosition(i, j)->widget());

				if (button1->isBomb()){
					
					// increments for every additional mine
					numBombsInArea++;

					}
			}
		}
	}

	return numBombsInArea;
}

/*
 * buttonClicked()
 * param: void
 * description: will be called once a button is left clicked
 * return: void
 */

void GridExample::buttonClicked() {
        button *clickedButton = qobject_cast<button *>(sender());
        if (clickedButton) {
            // Handle button click here
	       	int row = -1, col = -1;
		// gets row and col of button 
		row = clickedButton->getRow();
		col = clickedButton->getCol();
		QGridLayout *gridLayout = qobject_cast<QGridLayout *>(layout());
		
		// checks if the button is a bomb 
		if (clickedButton->isBomb()){
			// if so sets an icon and displays a message saying the player died and asking if the player would like to retry
			clickedButton->setIcon(QIcon("./bomb_explode.png"));
			QString msg = "Sorry, you pressed a bomb";
			QMessageBox::StandardButton reply = QMessageBox::question(this, "Ouch!", msg + "\n Do you want to restart?", QMessageBox::Yes | QMessageBox::No);
			
			// if the player would like to retry, restartGame() is called
			if (reply == QMessageBox::Yes){
				restartGame();
				
				
			}
			// otherwise will close the window
			else{
				close();
			}
			
		}
		// if the button is not a bomb, will then check the number of adjacent bombs if the buttons adjacentBombCount is not 0 
		else{
			
			if (clickedButton->getAdjacentBombCount() != 0){
				// will decrement the number of buttons to win
				this->numTillWin--;
				clickedButton->setVisited(true);
				clickedButton->setText(QString::number(clickedButton->getAdjacentBombCount()));
						}
			// otherwise will clear all adjacent button till buttons are reached that dont have a adjacentBombCount of 0
			else{
				
				clearZeroAdjacentButtons(clickedButton->getRow(), clickedButton->getCol());
			}
			

		}
		
		// checks if the player has won yet
		if (this->numTillWin == 0){
			//  if so will display a congratulations method 
			QString msg = "Congratulations! You Won!";
			QMessageBox::StandardButton reply = QMessageBox::question(this, "Woohoo!", msg + "\n Do you want to restart?", QMessageBox::Yes | QMessageBox::No);
			
			if (reply == QMessageBox::Yes){
				restartGame();
			}
			else{
				close();
			}
		}

		
		
       	}
    }

/*
 * clearZeroAdjacentButtons()
 * params: row and column of the button we need to check
 * description: to clear the clean mines 
 * return: void
 */

void GridExample::clearZeroAdjacentButtons(int row, int col){
	// checks to make sure the row and col are in the correct range
	if (row >= 0 && row < gridLayout->rowCount() && col >= 0 && col < gridLayout->columnCount()){
		button *button1 = qobject_cast<button*>(gridLayout->itemAtPosition(row, col)->widget());
		// checks if the mine is clear and has nto been visited
		if (button1 && button1->getAdjacentBombCount() == 0 && !button1->isVisited()){
			// it will then set visited to true to show that it has been pressed, the button will also become flat to show the player
			button1->setVisited(true);

			button1->setFlat(true);
			this->numTillWin--;	
			// will then recursively call aroung the 8 surrounding cells
			clearZeroAdjacentButtons(row -1, col-1);
			clearZeroAdjacentButtons(row , col-1);
			clearZeroAdjacentButtons(row+1,col-1 );
			clearZeroAdjacentButtons(row-1, col);
			
			clearZeroAdjacentButtons(row+1,col);
			clearZeroAdjacentButtons(row-1, col+1);
			clearZeroAdjacentButtons(row, col+1);
			clearZeroAdjacentButtons(row+1, col+1);
		}else {
			// checks if the button that the function is being called on does indeed have a mine in its area and it has not been visited
			if (button1 && button1->getAdjacentBombCount() != 0 && !button1->isVisited()){
				// will then set the text for the button to show the number of mines surrounding
				button1->setText(QString::number(button1->getAdjacentBombCount()));
				// will decrement numTillWin 
				this->numTillWin--;
				// and will set the buttons visited to true
				button1->setVisited(true);
			}
		}
	}
	
}

/*
 * buttonRightClicked()
 * param: void
 * description: handles the buttons when they are right clicked
 * return: void
 */

void GridExample::buttonRightClicked(){
		
		button *clickedButton = qobject_cast<button *>(sender());
		if (clickedButton){
//			int row = -1, col = -1;
			QGridLayout *gridLayout = qobject_cast<QGridLayout *>(layout());
/*
			for (int i = 0; i <gridLayout->rowCount(); ++i){
				for (int j = 0; j < gridLayout->columnCount(); ++j){
					if (gridLayout->itemAtPosition(i, j)->widget()== clickedButton){
						row = i;
						col = j;
						break;
					}
				}
				if (row != -1)
					break;
			}

*/			// checks if the button has been visited and if the text on the button is not  already a question mark

			if (clickedButton->isVisited() == true && clickedButton -> text() != "?"){
				// if so will clear the icon and place a ?
				clickedButton ->clearIcon();
				clickedButton->setText("?");
		
			}
			// if the buttons text is already a ? will then clear the icon and go to the default version of the button
			else if (clickedButton ->text() == "?"){
				clickedButton->setText("");
				clickedButton -> clearIcon();
				clickedButton->setVisited(false);
				
			}
			// otherwise, will set a flag as the icon

			else{
				clickedButton -> setIcon(QIcon("./mine_flag.png"));
				clickedButton->setVisited(true);

				
			}
		}
	}


