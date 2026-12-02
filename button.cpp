/*
 *Author: Annabel Irani
 *Description: Subclass of button to allow right click function
 *Date: Feb 6, 2024
 */
#include "button.h"
// including header file

// Constructor function
// Param: int row = row of the button location. int col = col of the button location. widget of the parent
button::button(int row, int col, QWidget *parent):
	QPushButton(parent), row(row), col(col), bomb(false), adjacentBombCount(0), visited(false)
{
}

/*
 * getRow()
 * description: to return the row of the button
 * return: int value coordinate
 */
int button::getRow() const
{
	return row;
}
/*
 * getCol()
 * description: to return the column of the button
 * return: int value coordinate
 */
int button::getCol() const
{
	return col;
}
/*
 * isBomb()
 * decription: checks if the current value is a mine and returns a boolean variable
 * return: boolean, true or false
 */
bool button::isBomb() const
{
	return bomb;
}


/*
 * setIsBomb()
 * param: takes in the boolean value for the button
 * description: is a function that is able to set the buttons bomb value to true or false depending on the inputted parameters
 * return: void
 */
void button::setIsBomb(bool value)
{
	bomb = value;
}

/*
 * setVisited()
 * param: takes in a boolean visited value and sets the instance variable visited of the button to truwe or false, so that way the programmer can switch back and forth from visited and not.
 * description: function that is used to track which buttons have been visited and which have not been visited
 */
void button::setVisited(bool visited){
	this->visited = visited;
}

/*
 * isVisited()
 * param: void
 * description: returns the buttons visited value for use in other functions
 * return: the buttons instance variable
 */
bool button::isVisited() const{
	return visited;
}
/*
 * getAdjacentBombCount()
 * param: void
 * description: is able to be called to see how many mines are the parameter of the button
 * return: int; returns the adjacentMineCount of the button
 */
int button::getAdjacentBombCount() const
{
	return adjacentBombCount;
}
/*
 * setAdjacentMineCount()
 * param: int value 
 * description: takes an int value to set the buttons adjacentMineCount to that value
 * return: void
 */
void button::setAdjacentBombCount(int value)
{
	adjacentBombCount = value;
}
/*
 * incrementAdjacentMineCount()
 * param: void
 * description: to update the adjacentMineCount of a button
 * return: void
 */
void button::incrementAdjacentBombCount()
{
	++adjacentBombCount;
}
/*
 * clearIcon()
 * param: void
 * description: to clear the icon of a button
 * return: void
 */
void button::clearIcon()
{
	setIcon(QIcon());
}
/*
 * description: function to trigger a right click effect
 * param: click
 * return: void
 */
void button::mousePressEvent(QMouseEvent *e)
{
	if (e->button() == Qt::RightButton)
		emit rightClicked();

	QPushButton::mousePressEvent(e);
}

