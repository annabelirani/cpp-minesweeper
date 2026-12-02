/*
 * Author: Annabel Irani
 * Description: Header file for the button class
 * Date: Feb 6, 2024
 */
#ifndef BUTTON_H
#define BUTTON_H

#include <QPushButton>
#include <QMouseEvent>

class button : public QPushButton
{
	Q_OBJECT
	
public:
	explicit button(int row, int col, QWidget *parent = nullptr);


	int getRow() const;
	int getCol() const;
	bool isBomb() const;
	void setIsBomb(bool value);
	void setVisited(bool value);
	bool isVisited() const;
	int getAdjacentBombCount() const;
	void setAdjacentBombCount(int value);
	void incrementAdjacentBombCount();
	void clearIcon();

protected:
	void mousePressEvent(QMouseEvent *e) override;

signals:
	void rightClicked();

public slots:

private:
	bool visited;
	int row;
	int col;
	bool bomb;
	int adjacentBombCount;
};

#endif

