#pragma once
#include<windows.h>

using namespace std;




//--------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------Helpers-------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------------------------------------------------------------


void appendString(const wchar_t* toAppend, wchar_t* buffer, int& i) {
    for (int j = 0; toAppend[j] != L'\0'; j++) {
        buffer[i++] = toAppend[j];
    }
    buffer[i] = L'\0';
}


void appendInt(int num, wchar_t* buffer, int& i) {
    if (num == 0) {
        buffer[i++] = L'0';
        buffer[i] = L'\0';
    }


    // now i will convert this no into char
    wchar_t temp[20];
    int j = 0;
    while (num > 0) {
        temp[j++] = (wchar_t)(L'0' + num % 10);
        num /= 10;
    }

    // now copy this in reverse to buffer
    while (j > 0) {
        buffer[i++] = temp[--j];
    }

    buffer[i] = L'\0';
}



void makePageNo(int num, wchar_t* buffer)
{
    int i = 0;
    // first fill buffer
    buffer[i++] = L'-';
    buffer[i++] = L' ';

    // now i will convert this no into char
    wchar_t temp[20];
    int j = 0;
    while (num > 0) {
        temp[j++] = (wchar_t)(L'0' + num % 10);
        num /= 10;
    }

    // now copy this in reverse to buffer
    while (j > 0) {
        buffer[i++] = temp[--j];
    }

    buffer[i++] = L' ';
    buffer[i++] = L'-';
    buffer[i++] = L'\0';
}



void makeDocString(int curr, int total, wchar_t* buffer) {
    int i = 0;
    buffer[i++] = L'[';
    buffer[i++] = L'D';
    buffer[i++] = L'O';
    buffer[i++] = L'C';
    buffer[i++] = L' ';

    // As there will be max 10  tabs
    if (curr == 10) {
        buffer[i++] = L'1';
        buffer[i++] = L'0';
    }
    else {
        buffer[i++] = wchar_t(L'0' + curr);
    }


    buffer[i++] = L'/';

    // As there will be max 10  tabs
    if (total == 10) {
        buffer[i++] = L'1';
        buffer[i++] = L'0';
    }
    else {
        buffer[i++] = wchar_t(L'0' + total);
    }



    buffer[i++] = L']';
    buffer[i] = L'\0';
}


void WriteToBottomBar(HDC hdc, RECT bottomRect, const wchar_t* text, int allign) {
    // for string length
    int len = 0;
    while (text[len] != L'\0')
        len++;

    // now i have this in char i will now print it to screen
    SIZE size;
    GetTextExtentPoint32(hdc, text, len, &size);   // this gives exact pixel size of string

    // first find the lenght and height of our target box
    int targetX = bottomRect.right - bottomRect.left;
    int targetY = bottomRect.bottom - bottomRect.top;

    // now find exact start X and Y coordinates of the box and set them in the target rectangle

    int startX = 0;

    // I have passed allign 
    // here 0 means left allign, 1 means centre and 2 means right
    if (allign == 0) {
        startX = bottomRect.left + 20;       // 20 pixels from left side
    }
    else if (allign == 1) {
        startX = bottomRect.left + targetX / 2 - size.cx / 2;           // as 700 is half length of page so substract half length of string from it
    }
    else if (allign == 2) {
        startX = bottomRect.right - size.cx - 20;          // 20 pixels from right end
    }

    int startY = bottomRect.top + targetY / 2 - size.cy / 2;   // as my columns will end at 650 for 20 lines also sustracting the scroll difference

    TextOutW(hdc, startX, startY, text, len);

}

wchar_t toLower(wchar_t c)
{
    if (c >= 'A' && c <= 'Z')
        c = c + 32;

    return c;
}

int findSearch(wchar_t* buffer, int textLen, wchar_t* search, int searchLen, int startIndex)
{

    // first i will start a loop from the start index of the text line
    for (int i = startIndex; i < textLen - searchLen; i++) {

        bool match = true;

        // in this loop i will search for this words
        for (int j = 0; j < searchLen; j++) {

            if (toLower(buffer[i + j]) != toLower(search[j])) {
                // if this is not equal means the word is not here
                // then we make the match bool false and break from innner loop
                match = false;
                break;
            }
        }

        // if in this whole loop match is not made false means word is found here
        if (match) {
            return i;       // i would be the index of word where it is found
        }
    }


    // if not matched i will return -1
    return -1;

}

int stringToInt(wchar_t* str)
{
    int num = 0;
    for (int i = 0; str[i] != L'\0'; i++) {

        if (str[i] >= L'0' && str[i] <= L'9') {
            num *= 10;
            num += (str[i] - '0');
        }

    }
    return num;
}











//=============================================================================================================================================================
//=============================================================================================================================================================
//=============================================================================================================================================================
//=============================================================================================================================================================


















//--------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------SearchHistory.h-------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------------------------------------------------------------

struct SearchHistory {
    wchar_t word[150];
    int count;
};








//=============================================================================================================================================================
//=============================================================================================================================================================
//=============================================================================================================================================================
//=============================================================================================================================================================


























//--------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------Point.h-------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------------------------------------------------------------

struct Point {
    int x;
    int y;
    Point() : x(0), y(0) {}
    Point(int x, int y) : x(x), y(y) {}
};







//=============================================================================================================================================================
//=============================================================================================================================================================
//=============================================================================================================================================================
//=============================================================================================================================================================




























//--------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------Line.h-------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------------------------------------------------------------

class Line {
private:
    wchar_t* characters;         // dynamically allocated to hold characters
    int charsPerLine;            // user inputed
    int currentChar;            // characters currently typed
    int cursorPos;
public:
    Line(int n);
    ~Line();
    int getCursorPos();
    int getCurrentChar();
    wchar_t* getCharacters();
    void setCursorPos(int x);
    void moveCursorToEnd();
    bool addToLine(wchar_t ch, wchar_t* choppedword);
    void draw(HDC hdc, int pixelX, int pixelY, wchar_t* search, int searchLen, bool searching, int allignmentMode);
    bool backspace();
    Point getPixel(HDC hdc, int pixelX, int pixelY, int allignmentMode, int targetIndex);
    bool moveRight();
    bool moveLeft();
    void detectMouse(HDC hdc, int pixelX, int pixelY, int startX, int startY, int allignmentMode);
    void splitAtCursor(wchar_t* LineBuffer);
    void addSplittedLine(wchar_t* LineBuffer);
    void highlightSelection(HDC hdc, int startX, int startY, int allignmentMode, int selStart, int selEnd);
};








//--------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------Line.cpp-------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------------------------------------------------------------

Line::Line(int n)
{
	characters = new wchar_t[n + 22];
	charsPerLine = n;
	currentChar = 0;
	cursorPos = 0;
}

Line::~Line()
{
	delete[] characters;
}

int Line::getCursorPos()
{
	return cursorPos;
}

int Line::getCurrentChar()
{
	return currentChar;
}

wchar_t* Line::getCharacters()
{
	return characters;
}

void Line::setCursorPos(int x)
{
	if (x < 0)
		x = 0;

	if (x > currentChar)     // to make sure that the set cursor does not go ahead of the typed characters
		cursorPos = currentChar;
	else
		cursorPos = x;
}

void Line::moveCursorToEnd()    // when we change line by moving left cursor comes to the end
{
	cursorPos = currentChar;
}

bool Line::addToLine(wchar_t ch, wchar_t* choppedword)
{

	// first i will copy all characters from currentchar to cursor Position to right to make space for added word
	for (int i = currentChar; i >= cursorPos; i--)
		characters[i + 1] = characters[i];         // as i have one extra space at end of buffer

	characters[cursorPos] = ch;
	currentChar++;
	cursorPos++;

	characters[currentChar] = L'\0';


	if (currentChar > charsPerLine) {
		// here i will check if the character is being chopped
		// i will first get the last character entered
		wchar_t prev = characters[currentChar - 1];

		// now i will find the space index
		int i = 0;
		for (i = currentChar - 1; i >= 0; i--) {
			if (characters[i] == L' ')
				break;
		}

		if (i >= 0) {       // safety check

			// now this is the index where there is a space and word begins, now i will copy that to the buffer
			int k = 0;
			for (int j = i + 1; j < currentChar; j++) {
				choppedword[k++] = characters[j];
			}
			choppedword[k] = L'\0';

			// also remove this word from current line
			currentChar = i;          // make the character where space found maximum character
			characters[currentChar] = L'\0';

		}
		else {   // it means that there is no space  so we take the last character and put it in the buffer
			choppedword[0] = characters[currentChar - 1];
			choppedword[1] = L'\0';
			currentChar--;
			characters[currentChar] = L'\0';
		}

		return false;
	}

	return true;
}

void Line::draw(HDC hdc, int pixelX, int pixelY, wchar_t* search, int searchLen, bool searching, int allignmentMode)
{
	if (currentChar == 0)
		return;


	SIZE singleCharSize;
	GetTextExtentPoint32W(hdc, L"1", 1, &singleCharSize);


	int columnWidth = charsPerLine * singleCharSize.cx;


	// first i will measure the total width of my current text in this line
	SIZE size;
	GetTextExtentPoint32W(hdc, characters, currentChar, &size);

	int textLen = size.cx;
	int startX = pixelX;

	// Now on the base of allignment mode i will select different start X location
	if (allignmentMode == 1) {              // for centre alligned
		startX = pixelX + columnWidth / 2 - textLen / 2;      // by substracting half text lenght text would remain perfectly centered
	}
	else if (allignmentMode == 2) {          // for right alligned
		startX = pixelX + columnWidth - textLen;  // this would draw complete line perfectly with the right boundary of column
	}
	// for justified everything will be different , we want our words to be perfectly placed with equal spaces in between them
	else if (allignmentMode == 3) {          // for justified

		// first i will count the no of gaps in this line
		int gaps = 0;
		for (int i = 0; i < currentChar; i++) {
			if (characters[i] == L' ' && characters[i + 1] != L'\0')
				gaps++;
		}

		// now as i have the no of gaps here and also the column width, i would first find the extra space by substracting text length from column width
		int emptySpace = columnWidth - textLen;

		// first i would check if either there are no gaps or the empty space is alot i would draw it simply like left alligned line
		if (gaps == 0 || emptySpace > (columnWidth / 3)) {
			;    // i will keep this empty and let it fall through to next code
		}

		// if we do not need to go to left allign
		else {

			// now i will find the space needed between words
			int spaceToPut = emptySpace / gaps;
			// also calculate the left spaces
			int leftSpaces = emptySpace % gaps;

			int currentIndex = 0;
			int currentX = pixelX;

			SIZE size;



			while (currentIndex < currentChar) {

				// i will find the next space to locate the end of current word
				int nextSpace = currentIndex;
				while (nextSpace < currentChar && characters[nextSpace] != L' ')
					nextSpace++;


				// now i have the index where this word will end i will first find if this text is being searched
				int wordLen = nextSpace - currentIndex;

				int matchFound = -1;
				if (searching && searchLen > 0) {

					matchFound = findSearch(characters, currentChar, search, searchLen, currentIndex);

					// if the word is found in anyother words occuring after next space index do not consider tat
					if (matchFound >= nextSpace) {
						matchFound = -1;
					}
				}

				// if we have found it we would first draw the normal word then go towards the highlighted part
				if (matchFound != -1) {

					// first draw the simple part
					if (matchFound > currentIndex) {
						SetBkMode(hdc, TRANSPARENT);

						TextOutW(hdc, currentX, pixelY, characters + currentIndex, matchFound - currentIndex);

						// also i will need to increase the x pixels currently by getting size of the characters drawn
						GetTextExtentPoint32W(hdc, characters + currentIndex, matchFound - currentIndex, &size);
						// now move the pixel ahead by this lenght
						currentX += size.cx;

					}

					// then draw the highlighted part
					// now i will draw the searched word
					SetBkMode(hdc, OPAQUE);  // opaque for the background to be showed
					SetBkColor(hdc, RGB(255, 255, 0));     // yellow color
					SetTextColor(hdc, RGB(0, 0, 0));          // black color

					TextOutW(hdc, currentX, pixelY, characters + matchFound, searchLen);

					// now move the index forward by calculating size
					GetTextExtentPoint32W(hdc, characters + matchFound, searchLen, &size);
					// now move the pixel ahead by this lenght
					currentX += size.cx;



					// now i will draw the remaining text which is not highlighted
					int afterSearchIndex = matchFound + searchLen;
					int afterSearchLen = nextSpace - afterSearchIndex;
					SetBkMode(hdc, TRANSPARENT);
					// draw if there is any text to draw
					if (afterSearchLen > 0) {
						TextOutW(hdc, currentX, pixelY, characters + afterSearchIndex, afterSearchLen);

						// also i will need to increase the x pixels currently by getting size of the characters drawn
						GetTextExtentPoint32W(hdc, characters + afterSearchIndex, afterSearchLen, &size);
						// now move the pixel ahead by this lenght
						currentX += size.cx;
					}

				}
				else {      // if match is not found i will just draw the text normally
					SetBkMode(hdc, TRANSPARENT);

					TextOutW(hdc, currentX, pixelY, characters + currentIndex, wordLen);

					// also i will need to increase the x pixels currently by getting size of the characters drawn
					GetTextExtentPoint32W(hdc, characters + currentIndex, wordLen, &size);
					// now move the pixel ahead by this lenght
					currentX += size.cx;
				}


				// now i will draw the space required for justified allignment
				if (nextSpace < currentChar && characters[nextSpace + 1] != L' ') {

					// first i would get the size of one space
					GetTextExtentPoint32W(hdc, L" ", 1, &size);

					// now i will find the spaces to put between words
					int stretch = spaceToPut;

					if (leftSpaces > 0) {
						stretch++;             // add one left over space too and decrease it
						leftSpaces--;
					}

					currentX += size.cx + stretch;

				}


				// also move the current index ahead to character ahead next space
				currentIndex = nextSpace + 1;


			}

			// Also return at the end as i have drawn completely
			return;

		}




	}




	// if we are not trying to search we will simply draw the text on line
	if (!searching || searchLen == 0) {
		TextOutW(hdc, startX, pixelY, characters, currentChar);
		return;
	}


	// if it is searching than we will have to first search and divide on basis of it
	int currentIndex = 0;
	int currentX = startX;  // we will change these pixels as we draw text

	while (currentIndex < currentChar) {

		int result = findSearch(characters, currentChar, search, searchLen, currentIndex);

		// first we check if the index is not found we simply draw the line
		if (result == -1) {
			TextOutW(hdc, currentX, pixelY, characters + currentIndex, currentChar - currentIndex);
			break;
		}

		// if not it means text is found so first i will draw normally till the index on which the search occured
		// if our found index is ahead of current
		if (result > currentIndex) {

			// i draw the text till search index and its length will be the result index found - currentIndex
			TextOutW(hdc, currentX, pixelY, characters + currentIndex, result - currentIndex);

			// also i will need to increase the x pixels currently by getting size of the characters drawn
			GetTextExtentPoint32W(hdc, characters + currentIndex, result - currentIndex, &size);
			// now move the pixel ahead by this lenght
			currentX += size.cx;

		}

		// now i will draw the searched word
		SetBkMode(hdc, OPAQUE);  // opaque for the background to be showed
		SetBkColor(hdc, RGB(255, 255, 0));     // yellow color
		SetTextColor(hdc, RGB(0, 0, 0));          // black color

		TextOutW(hdc, currentX, pixelY, characters + result, searchLen);

		// now move the index forward by calculating size
		GetTextExtentPoint32W(hdc, characters + result, searchLen, &size);
		// now move the pixel ahead by this lenght
		currentX += size.cx;

		// also move our index forward by the word we just highLighted
		currentIndex = result + searchLen;

		// at the end also change the background mode back
		SetBkMode(hdc, TRANSPARENT);


	}

}

bool Line::backspace()
{
	if (cursorPos <= 0)
		return false;

	// loop and bring all characters backwards by one index to overrite the backespaced word
	for (int i = cursorPos; i <= currentChar; i++)
		characters[i - 1] = characters[i];

	currentChar--;
	cursorPos--;

	return true;

}

Point Line::getPixel(HDC hdc, int pixelX, int pixelY, int allignmentMode, int targetIndex)
{
	// first i will measure the total width of my current text in this line
	SIZE size;
	GetTextExtentPoint32W(hdc, characters, currentChar, &size);

	int textLen = size.cx;
	int startX = pixelX;

	SIZE singleCharSize;
	GetTextExtentPoint32W(hdc, L"1", 1, &singleCharSize);


	int columnWidth = charsPerLine * singleCharSize.cx;

	// Now on the base of allignment mode i will select different start X location
	if (allignmentMode == 1) {              // for centre alligned
		startX = pixelX + columnWidth / 2 - textLen / 2;      // by substracting half text lenght text would remain perfectly centered
	}
	else if (allignmentMode == 2) {          // for right alligned
		startX = pixelX + columnWidth - textLen;  // this would draw complete line perfectly with the right boundary of column
	}
	// for justified everything will be different , we want our words to be perfectly placed with equal spaces in between them
	else if (allignmentMode == 3) {          // for justified

		// first i will count the no of gaps in this line
		int gaps = 0;
		for (int i = 0; i < currentChar; i++) {
			if (characters[i] == L' ' && characters[i + 1] != L'\0')
				gaps++;
		}

		// now as i have the no of gaps here and also the column width, i would first find the extra space by substracting text length from column width
		int emptySpace = columnWidth - textLen;

		// first i would check if there are gaps and space is also enough to justify
		if (gaps > 0 && emptySpace < (columnWidth / 3)) {

			// now i will find the space needed between words
			int spaceToPut = emptySpace / gaps;
			// also calculate the left spaces
			int leftSpaces = emptySpace % gaps;

			int currentIndex = 0;
			int currentX = pixelX;

			while (currentIndex < currentChar) {

				// i will find the next space to locate the end of current word
				int nextSpace = currentIndex;
				while (nextSpace < currentChar && characters[nextSpace] != L' ')
					nextSpace++;


				// if our cursor is inside this word
				if (targetIndex <= nextSpace) {
					GetTextExtentPoint32W(hdc, characters + currentIndex, targetIndex - currentIndex, &size);
					currentX += size.cx;
					Point P = { currentX, pixelY };
					return P;
				}



				// now i have the index where this word will end i will first find if this text is being searched
				int wordLen = nextSpace - currentIndex;
				// also i will need to increase the x pixels currently by getting size of the characters drawn
				GetTextExtentPoint32W(hdc, characters + currentIndex, wordLen, &size);
				// now move the pixel ahead by this lenght
				currentX += size.cx;


				// now i will draw the space required for justified allignment
				if (nextSpace < currentChar) {

					// first i would get the size of one space
					GetTextExtentPoint32W(hdc, L" ", 1, &size);

					// now i will find the spaces to put between words
					int stretch = spaceToPut;

					if (leftSpaces > 0) {
						stretch++;             // add one left over space too and decrease it
						leftSpaces--;
					}

					currentX += size.cx + stretch;

				}


				// also move the current index ahead to character ahead next space
				currentIndex = nextSpace + 1;


			}

			Point P = { currentX, pixelY };

			return P;

		}

	}


	// now for standard math for left right and centre
	GetTextExtentPoint32W(hdc, characters, targetIndex, &size);
	Point P;
	P.x = startX + size.cx;
	P.y = pixelY;

	return P;
}

bool Line::moveRight()
{
	if (cursorPos < currentChar) {
		cursorPos++;
		return true;
	}
	return false;
}

bool Line::moveLeft()
{
	if (cursorPos > 0) {
		cursorPos--;
		return true;
	}
	return false;
}

void Line::detectMouse(HDC hdc, int pixelX, int pixelY, int startX, int startY, int allignmentMode)
{
	SIZE singleCharSize;
	GetTextExtentPoint32W(hdc, L"1", 1, &singleCharSize);


	int columnWidth = charsPerLine * singleCharSize.cx;

	// here i am using the built in size struct of windows and use the windows function to read the size till the current X position
	SIZE size;

	// this function calculates the size of all the characters and gives me exact pixels
	GetTextExtentPoint32W(hdc, characters, currentChar, &size);

	int textLen = size.cx;

	int realX = startX;

	if (allignmentMode == 1) {              // for centre alligned
		realX = startX + columnWidth / 2 - textLen / 2;      // by substracting half text lenght text would remain perfectly centered
	}
	else if (allignmentMode == 2) {          // for right alligned
		realX = startX + columnWidth - textLen;  // this would draw complete line perfectly with the right boundary of column
	}
	// for justified everything will be different , we want our words to be perfectly placed with equal spaces in between them
	else if (allignmentMode == 3) {          // for justified

		// first i will count the no of gaps in this line
		int gaps = 0;
		for (int i = 0; i < currentChar; i++) {
			if (characters[i] == L' ' && characters[i + 1] != L'\0')
				gaps++;
		}

		// now as i have the no of gaps here and also the column width, i would first find the extra space by substracting text length from column width
		int emptySpace = columnWidth - textLen;

		// first i would check if there are gaps and space is also enough to justify
		if (gaps > 0 && emptySpace < (columnWidth / 3)) {

			// now i will find the space needed between words
			int spaceToPut = emptySpace / gaps;
			// also calculate the left spaces
			int leftSpaces = emptySpace % gaps;

			int currentIndex = 0;
			int currentX = startX;


			// if user clicked to left of text move to start of line
			if (pixelX <= currentX) {
				cursorPos = 0;
				return;
			}


			while (currentIndex < currentChar) {

				// i will find the next space to locate the end of current word
				int nextSpace = currentIndex;
				while (nextSpace < currentChar && characters[nextSpace] != L' ')
					nextSpace++;


				// check every character within the word we are looking at
				for (int i = currentIndex + 1; i <= nextSpace; i++) {

					// get length of current text on going in scan
					GetTextExtentPoint32W(hdc, characters + currentIndex, i - currentIndex, &size);

					int currentTextPos = currentX + size.cx;

					// if at any point our clicked pixel X becomes to the left of this text position we have found our cursor Position
					if (pixelX <= currentTextPos) {
						cursorPos = i - 1;       // the cursor is at last character
						return;
					}

				}






				// now i have the index where this word will end i will first find if this text is being searched
				int wordLen = nextSpace - currentIndex;
				// also i will need to increase the x pixels currently by getting size of the characters drawn
				GetTextExtentPoint32W(hdc, characters + currentIndex, wordLen, &size);
				// now move the pixel ahead by this lenght
				currentX += size.cx;


				// now i will draw the space required for justified allignment
				if (nextSpace < currentChar) {

					// first i would get the size of one space
					GetTextExtentPoint32W(hdc, L" ", 1, &size);

					// now i will find the spaces to put between words
					int stretch = spaceToPut;

					if (leftSpaces > 0) {
						stretch++;             // add one left over space too and decrease it
						leftSpaces--;
					}

					currentX += size.cx + stretch;

					if (pixelX < currentX) {
						cursorPos = nextSpace;
						return;
					}

				}


				// also move the current index ahead to character ahead next space
				currentIndex = nextSpace + 1;


			}

			cursorPos = currentChar;

			return;

		}

	}





	// if user clicked to left of text move to start of line
	if (pixelX <= realX) {
		cursorPos = 0;
		return;
	}


	for (int i = 1; i <= currentChar; i++) {

		// get length of current text on going in scan
		GetTextExtentPoint32W(hdc, characters, i, &size);

		int currentTextPos = realX + size.cx;

		// if at any point our clicked pixel X becomes to the left of this text position we have found our cursor Position
		if (pixelX <= currentTextPos) {
			cursorPos = i - 1;       // the cursor is at last character
			return;
		}

	}

	// the case remaining is if they clicked on right of text
	cursorPos = currentChar;        // move to end of line



}

void Line::splitAtCursor(wchar_t* lineBuffer)
{
	// if enter is pressed i will splice the line at this point and copy all the elements ahead of it to the buffer given
	int j = 0;
	for (int i = cursorPos; i < currentChar; i++) {
		lineBuffer[j++] = characters[i];
	}
	lineBuffer[j] = L'\0';

	// also decrease no of chars for this line
	currentChar = cursorPos;
	characters[currentChar] = L'\0';
}

void Line::addSplittedLine(wchar_t* lineBuffer)
{
	// first i will reset the attributes of line
	currentChar = 0;
	cursorPos = 0;
	characters[0] = L'\0';


	// now i will loop and add the buffer here
	int i = 0;
	for (i = 0; lineBuffer[i] != L'\0'; i++)
		characters[i] = lineBuffer[i];
	characters[i] = L'\0';
	currentChar = i;
	cursorPos = 0;     // cursor will be at start of new line
}

void Line::highlightSelection(HDC hdc, int startX, int startY, int allignmentMode, int selStart, int selEnd)
{

	// if there is nothing to highlight just return
	if (selStart == -1 || selEnd == -1 || selStart == selEnd)
		return;


	// if not get both the points exactly
	Point p1 = getPixel(hdc, startX, startY, allignmentMode, selStart);
	Point p2 = getPixel(hdc, startX, startY, allignmentMode, selEnd);

	// create a rectangle for the selection area
	// to fill till end startY + 30 will be the end of lines height
	RECT selection = { p1.x,startY,p2.x,startY + 30 };

	HBRUSH highlightBrush = CreateSolidBrush(RGB(0, 120, 215));
	FillRect(hdc, &selection, highlightBrush);
	DeleteObject(highlightBrush);

}











//=============================================================================================================================================================
//=============================================================================================================================================================
//=============================================================================================================================================================
//=============================================================================================================================================================























//--------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------Column.h-------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------------------------------------------------------------

class Column {
private:
	Line** lines;
	int noOfLines;
	int currentLines;
	int cursorLine;
public:
	Column(int n, int noOfChars);
	~Column();
	int getCursorLine();
	int getCurrentLines();
	int getNoOfLines();
	int getCursorPosOnLine();
	int getCharCountOnLine();
	Line* getLine(int i);
	void setToTop();
	void setToBottom();
	void setCursorOnLine(int line, int jump);
	void setCursorLine(int l);
	bool addToColumn(wchar_t ch, wchar_t* columnOverflow);
	void draw(HDC hdc, int startX, int startY, wchar_t* search, int searchLen, bool searching, int allignmentMode, int* selStart, int* selEnd, int pageNo, int col);
	bool backspace();
	Point getPixel(HDC hdc, int pixelX, int pixelY, int allignmentMode);
	bool moveLeft();
	bool moveRight();
	bool moveUp();
	bool moveDown();
	void detectMouse(HDC hdc, int pixelX, int pixelY, int startX, int startY, int allignmentMode);
	bool enterPressed(wchar_t* columnBuffer);
};








//--------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------Column.cpp-------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------------------------------------------------------------


Column::Column(int n, int noOfChars)
{
	lines = new Line * [n];
	for (int i = 0; i < n; i++)
		lines[i] = new Line(noOfChars);

	noOfLines = n;
	currentLines = 0;
	cursorLine = 0;
}

Column::~Column()
{
	for (int i = 0; i < noOfLines; i++)
		delete lines[i];
	delete[] lines;
}

int Column::getCursorLine()
{
	return cursorLine;
}

int Column::getCurrentLines()
{
	return currentLines;
}

int Column::getNoOfLines()
{
	return noOfLines;
}

int Column::getCursorPosOnLine()
{
	return lines[cursorLine]->getCursorPos();
}

int Column::getCharCountOnLine()
{
	return lines[cursorLine]->getCurrentChar();
}

Line* Column::getLine(int i)
{
	return lines[i];
}

void Column::setToTop()
{
	cursorLine = 0;
	lines[cursorLine]->setCursorPos(0);
}

void Column::setToBottom()
{
	cursorLine = currentLines;
	lines[cursorLine]->moveCursorToEnd();       // goes to end of that line after changing column
}

void Column::setCursorOnLine(int line, int jump)
{
	lines[line]->setCursorPos(jump);
}

void Column::setCursorLine(int l)
{
	cursorLine = l;
}

bool Column::addToColumn(wchar_t ch, wchar_t* columnOverflow)
{
	// i will save the cursor on line
	int oldLineCursor = lines[cursorLine]->getCursorPos();
	// i will also find the index of current last character to find difference beteen both
	int charIndex = lines[cursorLine]->getCurrentChar();
	// now this is the difference from the cursor till the line end
	int difference = charIndex - oldLineCursor;

	int initialCursor = cursorLine;

	if (currentLines >= noOfLines)
		return false;

	wchar_t buffer[1000] = { L'\0' };
	// check if can be inserted in current line
	if (lines[cursorLine]->addToLine(ch, buffer))
		return true;        // return true if possible


	bool cursorNextLine = false;
	int bufferLength = 0;
	if (oldLineCursor >= lines[initialCursor]->getCurrentChar()) {

		cursorNextLine = true;          // this means that the word i was writing got chopped and moved to the next line
		// now to move the curser at perfect place i will count the number of characters that are in the buffer and moves
		for (int i = 0; buffer[i] != '\0'; i++)
			bufferLength++;

	}


	// i will make a taret line and tr to put it in to that
	int targetLine = cursorLine + 1;
	if (targetLine >= noOfLines) {        // checking the target lines for maximum no of lines too
		int i = 0;
		for (i = 0; buffer[i] != L'\0'; i++)
			columnOverflow[i] = buffer[i];

		columnOverflow[i] = L'\0';

		if (cursorNextLine && initialCursor + 1 >= noOfLines) {
			int exactJump = bufferLength - difference;    // this is the place here our cursor will be in next line

			if (exactJump < 0)     // safet check for negative jump
				exactJump = 0;

			cursorLine = noOfLines + exactJump;   // also transfer the exact jump perfectly here too
		}
		else
			cursorLine = initialCursor;

		return false;
	}

	// if it cannot be inserted in this line and it is last line of column return false



	while (buffer[0] != L'\0') {

		bool againOverflow = false;
		wchar_t temp[1000] = { L'\0' };




		// adding space at the end of falling words
		if (targetLine < noOfLines) {

			if (lines[targetLine]->getCurrentChar() > 0) {
				int len = 0;
				while (buffer[len] != '\0')
					len++;
				if (len > 0 && buffer[len - 1] != L' ') {
					buffer[len++] = L' ';   // add space
					buffer[len] = L'\0';  // then null terminator
				}


			}
		}



		// first i will check if target line has crossed total no of lines
		if (targetLine >= noOfLines) {
			// it cannot return false straightaay if it has some chopped ord it must be passes to the next column
			if (buffer[0] != L'\0') {

				int i = 0;
				for (i = 0; buffer[i] != L'\0'; i++)
					columnOverflow[i] = buffer[i];
				columnOverflow[i] = L'\0';

			}

			// this ensures that e move only when our cursor is actually on last line and fallin
			if (cursorNextLine && initialCursor + 1 >= noOfLines) {       // this check is for cursor falling off the page
				int exactJump = bufferLength - difference;    // this is the place here our cursor will be in next line

				if (exactJump < 0)     // safet check for negative jump
					exactJump = 0;

				// this is a signal that i have used to tell my page class that the cursor has overflowed
				// the page class will check hen cursor becomes greater than no of lines to check overflow
				cursorLine = noOfLines + exactJump;
			}
			else if (cursorNextLine) {       // this check if when cursor moves to next line normally and text is also sent
				cursorLine = initialCursor + 1;

				int exactJump = bufferLength - difference;    // this is the place here our cursor will be in next line

				if (exactJump < 0)     // safet check for negative jump
					exactJump = 0;

				lines[cursorLine]->setCursorPos(exactJump);

				if (cursorLine > currentLines)
					cursorLine = cursorLine;
			}
			else {  // means cursor stayed on same line
				cursorLine = initialCursor;
			}


			return false;
		}

		// now i will set the cursor of this target line at the start so text gets appended at the beginning
		lines[targetLine]->setCursorPos(0);




		int startIndex = 0;
		if (buffer[0] == L' ' && lines[targetLine]->getCurrentChar() == 0) {
			int count = 0;

			while (buffer[count] == L' ')
				count++;

			if (count > 1)
				startIndex = count - 1;
		}







		// if our target line is valid we loop through the buffer and try to insert it in the line
		for (int i = startIndex; buffer[i] != L'\0'; i++) {
			// i am making this buffer to pass to add line function so our main temp buffer does not get overwritten
			wchar_t smallBuffer[1000] = { L'\0' };

			if (!lines[targetLine]->addToLine(buffer[i], smallBuffer)) {
				againOverflow = true;

				// if this overflows i will allocate a new temp buffer to organize everthing in that i will first copy this small 
				// buffer than the temp buffer
				wchar_t newTemp[1000] = { L'\0' };
				int j;
				for (j = 0; smallBuffer[j] != L'\0'; j++)
					newTemp[j] = smallBuffer[j];

				if (temp[0] != L'\0') {
					newTemp[j++] = L' ';
				}


				// now also copy the temp buffer here
				for (int k = 0; temp[k] != L'\0'; k++)
					newTemp[j++] = temp[k];
				// add null terminator at the end
				newTemp[j] = L'\0';

				// Now i will cop this newTemp back to temp for further operations on it
				j = 0;
				for (j = 0; newTemp[j] != '\0'; j++)
					temp[j] = newTemp[j];
				temp[j] = L'\0';

			}

		}


		if (targetLine > currentLines)
			currentLines = targetLine;



		if (againOverflow) {

			// i will copyy this temporary buffer back to this buffer for next iteration
			// copy the temp buffer to original buffer
			int start = 0;
			while (temp[start] == L' ')
				start++;
			if (start > 1)
				start--;

			int j = 0;
			for (j = 0; temp[start] != L'\0'; j++) {
				buffer[j] = temp[start++];
			}
			buffer[j] = L'\0';

			targetLine++;
		}
		else {
			// means the buffer has fully fitted in this line
			buffer[0] = L'\0';
		}


	}

	if (cursorNextLine) {    // means cursor has moved to the next line
		cursorLine = initialCursor + 1;
		int exactJump = bufferLength - difference;    // this is the place here our cursor will be in next line

		if (exactJump < 0)     // safet check for negative jump
			exactJump = 0;

		lines[cursorLine]->setCursorPos(exactJump);    // set cursor to the length of chopped buffer

		if (cursorLine > currentLines)
			currentLines = cursorLine;      // to avoid a bug where cursor was getting stuck due to space at the end
	}
	else {
		cursorLine = initialCursor;
	}

	return true;
}

void Column::draw(HDC hdc, int startX, int startY, wchar_t* search, int searchLen, bool searching, int allignmentMode, int* selStart, int* selEnd, int pageNo, int col)
{
	// i will print lines at a difference of 30 pixels vertically
	// also adding an edge case check to avoid segmentation fault on last line
	for (int i = 0; i <= currentLines && i < noOfLines; i++) {



		int Y = startY + (30 * i);         // height for each line


		// to variables to store the coordinates of selection in this line
		int lineSelStart = -1;
		int lineSelEnd = -1;


		// if the start selection is not -1 which in start i had set it to means it has any points
		if (selStart[0] != -1) {


			// now i will calculate the wieghts again and also calculate the wight of current line to check if this line lies in the selection area
			int startWeight = (selStart[0] * 1000000ll) + (selStart[1] * 10000ll) + (selStart[2] * 100ll);
			int endWeight = (selEnd[0] * 1000000ll) + (selEnd[1] * 10000ll) + (selEnd[2] * 100ll);
			int currWeight = (pageNo * 1000000ll) + (col * 10000ll) + (i * 100ll);


			// if the current weight is completely outside selection
			if (currWeight<startWeight || currWeight>endWeight) {
				lineSelStart = -1;
				lineSelEnd = -1;
			}
			// if this line is both the start and end line of selection
			else if (currWeight == startWeight && currWeight == endWeight) {
				lineSelStart = selStart[3];       // pass the start and end characters given in arrays
				lineSelEnd = selEnd[3];
			}
			// if this line is start line
			else if (currWeight == startWeight) {
				lineSelStart = selStart[3];       // pass the start from array
				lineSelEnd = lines[i]->getCurrentChar();          // and end on end of this line
			}
			// if this line is the end line
			else if (currWeight == endWeight) {
				lineSelStart = 0;       // pass the start as 0 and end characters given in arrays
				lineSelEnd = selEnd[3];
			}
			// means this line is sandwiched between many lines
			else {
				lineSelStart = 0;        // add the whole line to selection
				lineSelEnd = lines[i]->getCurrentChar();
			}


		}

		// first i will draw the selection boxes
		lines[i]->highlightSelection(hdc, startX, startY + (30 * i), allignmentMode, lineSelStart, lineSelEnd);

		// and then the text on transparent background
		lines[i]->draw(hdc, startX, startY + (30 * i), search, searchLen, searching, allignmentMode);
	}
}

bool Column::backspace()
{
	// first i will call simple backspace
	if (lines[cursorLine]->backspace())
		return true;

	// if it returns false means it is backspacing to previous line
	if (currentLines <= 0)
		return false;

	currentLines--;
	cursorLine--;
	lines[cursorLine]->moveCursorToEnd();
	lines[cursorLine]->backspace();

	return true;
}

Point Column::getPixel(HDC hdc, int pixelX, int pixelY, int allignmentMode)
{
	// as there is a vertical drop of 30 pixel for every line that i write
	int Y = pixelY + 30 * cursorLine;

	return lines[cursorLine]->getPixel(hdc, pixelX, Y, allignmentMode, lines[cursorLine]->getCursorPos());
}

bool Column::moveLeft()
{
	if (lines[cursorLine]->moveLeft())       // if succeeds return true
		return true;

	// if not means it is end of line
	if (cursorLine > 0) {

		cursorLine--;

		// also move to end of this line
		lines[cursorLine]->moveCursorToEnd();
		return true;
	}


	return false;
}

bool Column::moveRight()
{
	if (lines[cursorLine]->moveRight())
		return true;

	// if no means end of line
	if (cursorLine < currentLines) {
		cursorLine++;
		lines[cursorLine]->setCursorPos(0);      // brings the cursor to start of next line
		return true;
	}

	return false;

}

bool Column::moveUp()
{
	if (cursorLine > 0) {
		int currentPos = lines[cursorLine]->getCursorPos();

		cursorLine--;

		// set the cursor on the same place on previous line
		lines[cursorLine]->setCursorPos(currentPos);

		return true;
	}

	return false;
}

bool Column::moveDown()
{
	if (cursorLine < currentLines) {
		int currentPos = lines[cursorLine]->getCursorPos();

		cursorLine++;

		// set the cursor on the same place on previous line
		lines[cursorLine]->setCursorPos(currentPos);

		return true;
	}

	return false;
}

void Column::detectMouse(HDC hdc, int pixelX, int pixelY, int startX, int startY, int allignmentMode)
{
	// here i ill calculate the Y point for mouse and hande it over to line to calculate the x point
	int clickedLine = (pixelY - startY) / 30; // as there is a gap of 30 pixels between lines

	// this ill give us the line number to go
	if (clickedLine > currentLines)
		clickedLine = currentLines;

	if (clickedLine < 0)
		clickedLine = 0;

	// now assigne the current cursor this position
	cursorLine = clickedLine;

	// passing the pixel in the next function as this is the exact Y line here our cursor will stand
	lines[cursorLine]->detectMouse(hdc, pixelX, pixelY, startX, startY + (cursorLine * 30), allignmentMode);

}


bool Column::enterPressed(wchar_t* columnBuffer)
{
	wchar_t lineBuffer[1000] = { L'\0' };
	lines[cursorLine]->splitAtCursor(lineBuffer);

	int lastLineIndex = noOfLines - 1;


	if (cursorLine == lastLineIndex) {
		// this means we are already in last line
		int i = 0;
		for (i = 0; lineBuffer[i] != L'\0'; i++)
			columnBuffer[i] = lineBuffer[i];
		columnBuffer[i] = L'\0';

		return false;

	}


	if (currentLines == lastLineIndex) {
		// seperate the last line
		wchar_t* lastLineBuffer = lines[lastLineIndex]->getCharacters();

		// this means we are already in last line
		int i = 0;
		for (i = 0; lastLineBuffer[i] != L'\0'; i++)
			columnBuffer[i] = lastLineBuffer[i];
		columnBuffer[i] = L'\0';
	}
	else {
		columnBuffer[0] = { L'\0' };
		currentLines++;
	}



	// if not so i will start to make space and push every line downwards
	// as currently i am not full so i will copy to last line and first save that last line
	Line* endLine = lines[lastLineIndex];

	for (int i = lastLineIndex; i > cursorLine + 1; i--) {
		lines[i] = lines[i - 1];
	}
	// adding the removed pointer back
	lines[cursorLine + 1] = endLine;

	// now our index cursorLine + 1  is free and here i will add the splitted line
	// now add this splitted buffer to cursorLine + 1
	lines[cursorLine + 1]->addSplittedLine(lineBuffer);

	cursorLine++;

	// if our column buffer is not empty return false
	if (columnBuffer[0] != L'\0')
		return false;

	return true;
}










//=============================================================================================================================================================
//=============================================================================================================================================================
//=============================================================================================================================================================
//=============================================================================================================================================================























//--------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------Page.h-------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------------------------------------------------------------

class Page {
private:
	Column** columns;
	int activeColumn;
	int cursorCol;
public:
	Page(int lines, int chars);
	~Page();
	int getCursorCol();
	int getActiveColumn();
	int getCursorPosOnLine();
	int getCharCountOnLine();
	Column* getColumn(int i);
	void setToTop();
	void setToBottom();
	void setCursorOnLine(int line, int jump);
	void setActiveCol(int c);
	bool addToPage(wchar_t ch, wchar_t* pageBuffer);
	void draw(HDC hdc, int pageNo, int scrollDiffY, wchar_t* search, int searchLen, bool searching, int allignmentMode, int* selStart, int* selEnd);
	bool backspace();
	Point getPixel(HDC hdc, int scrollDifY, int allignmentMode);
	bool moveLeft();
	bool moveRight();
	bool moveUp();
	bool moveDown();
	void detectMouse(HDC hdc, int pixelX, int pixelY, int scrollDiffY, int allignmentMode);
	bool enterPressed(wchar_t* pageBuffer);
};








//--------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------Page.cpp-------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------------------------------------------------------------


Page::Page(int lines, int chars)
{
	columns = new Column * [2];
	for (int i = 0; i < 2; i++)
		columns[i] = new Column(lines, chars);
	activeColumn = 0;
	cursorCol = 0;
}

Page::~Page()
{
	for (int i = 0; i < 2; i++)
		delete columns[i];
	delete[] columns;
}

int Page::getCursorCol()
{
	return cursorCol;
}

int Page::getActiveColumn()
{
	return activeColumn;
}

int Page::getCursorPosOnLine()
{
	return columns[activeColumn]->getCursorPosOnLine();
}

int Page::getCharCountOnLine()
{
	return columns[activeColumn]->getCharCountOnLine();
}

Column* Page::getColumn(int i)
{
	return columns[i];
}

void Page::setToTop()
{
	cursorCol = 0;
	columns[cursorCol]->setToTop();
}

void Page::setToBottom()
{
	cursorCol = activeColumn;
	columns[cursorCol]->setToBottom();       // goes to end of that line after changing column
}

void Page::setCursorOnLine(int line, int jump)
{
	columns[cursorCol]->setCursorOnLine(line, jump);
}

void Page::setActiveCol(int c)
{
	activeColumn = c;
	cursorCol = c;
}


bool Page::addToPage(wchar_t ch, wchar_t* pageBuffer)
{
	if (activeColumn >= 2)
		return false;

	wchar_t columnBuffer[1000] = { L'\0' };

	int cursorLineBefore = columns[cursorCol]->getCursorLine();   // save cursor line at start




	// saving the variables to calculate the exact jumps
	// i will save the cursor on line
	int oldLineCursor = columns[cursorCol]->getCursorPosOnLine();
	// i will also find the index of current last character to find difference beteen both
	int charIndex = columns[cursorCol]->getCharCountOnLine();
	// now this is the difference from the cursor till the line end
	int difference = charIndex - oldLineCursor;





	if (columns[cursorCol]->addToColumn(ch, columnBuffer))    // if can be added
		return true;

	// i will find the length of overflown buffer
	int overflownLen = 0;
	for (int i = 0; columnBuffer[i] != L'\0'; i++)
		overflownLen++;



	// if cannot be added then increase column
	int targetCol = cursorCol + 1;
	bool cursorFell = false;

	// if we are already in the active column then our cursor will fall off
	if (columns[cursorCol]->getCursorLine() >= columns[cursorCol]->getNoOfLines()) {
		cursorFell = true;

		// safely set the cursor back to bottom
		columns[cursorCol]->setToBottom();
	}





	while (columnBuffer[0] != L'\0') {

		bool againOverflow = false;
		wchar_t temp[1000] = { L'\0' };





		// first i will check if target line has crossed total no of lines
		if (targetCol >= 2) {
			// it cannot return false straightaay if it has some chopped word it must be passes to the next page
			if (columnBuffer[0] != L'\0') {

				int i = 0;
				for (i = 0; columnBuffer[i] != L'\0'; i++)
					pageBuffer[i] = columnBuffer[i];

				if (i > 0 && pageBuffer[i - 1] != L' ')
					pageBuffer[i++] = L' ';

				pageBuffer[i] = L'\0';

			}

			if (cursorFell)
				cursorCol = 2;     // means the text has moved to next page


			return false;
		}




		// adding space at the end of falling words
		if (targetCol < 2) {

			if (columns[targetCol]->getLine(0)->getCurrentChar() > 0) {
				int len = 0;
				while (columnBuffer[len] != '\0')
					len++;

				if (len > 0 && columnBuffer[len - 1] != L' ') {
					columnBuffer[len++] = L' ';   // add space
					columnBuffer[len] = L'\0';  // then null terminator
				}

			}

		}




		// set the text at the top of next column
		columns[targetCol]->setToTop();

		int startIndex = 0;
		if (columnBuffer[0] == L' ' && columns[targetCol]->getLine(0)->getCurrentChar() == 0) {
			int count = 0;

			while (columnBuffer[count] == L' ')
				count++;

			if (count > 1)
				startIndex = count - 1;
		}


		// if our target column is valid we loop through the buffer and try to insert it in the column
		for (int i = startIndex; columnBuffer[i] != L'\0'; i++) {
			// i am making this buffer to pass to add line function so our main temp buffer does not get overwritten
			wchar_t smallBuffer[1000] = { L'\0' };




			if (!columns[targetCol]->addToColumn(columnBuffer[i], smallBuffer)) {
				againOverflow = true;

				// if this overflows i will allocate a new temp buffer to organize everthing in that i will first copy this small 
				// buffer than the temp buffer
				wchar_t newTemp[1000] = { L'\0' };
				int j;
				for (j = 0; smallBuffer[j] != '\0'; j++)
					newTemp[j] = smallBuffer[j];

				if (temp[0] != L'\0') {
					newTemp[j++] = L' ';
				}

				// now also copy the temp buffer here
				for (int k = 0; temp[k] != '\0'; k++)
					newTemp[j++] = temp[k];
				// add null terminator at the end
				newTemp[j] = L'\0';

				// Now i will cop this newTemp back to temp for further operations on it
				j = 0;
				for (j = 0; newTemp[j] != '\0'; j++)
					temp[j] = newTemp[j];
				temp[j] = L'\0';



			}

		}


		if (againOverflow) {

			// i will copyy this temporary buffer back to this buffer for next iteration
			// copy the temp buffer to original buffer
			int start = 0;
			while (temp[start] == L' ')
				start++;
			if (start > 1)
				start--;

			int j = 0;
			for (j = 0; temp[start] != L'\0'; j++) {
				columnBuffer[j] = temp[start++];
			}
			columnBuffer[j] = L'\0';

			targetCol++;
		}
		else {
			// means the buffer has fully fitted in this line
			columnBuffer[0] = L'\0';
		}


	}


	if (cursorFell) {    // means cursor has moved to the next column
		if (cursorCol < 1) {
			cursorCol++;          // increament and set it at top
			activeColumn = cursorCol;

			int exactJump = overflownLen - difference;    // this is the place here our cursor will be in next line

			if (exactJump < 0)     // safet check for negative jump
				exactJump = 0;


			columns[cursorCol]->setCursorOnLine(0, exactJump);   // also move left by one to ignore space created
		}
		else {
			return false;
		}

	}

	return true;
}

void Page::draw(HDC hdc, int pageNo, int scrollDiffY, wchar_t* search, int searchLen, bool searching, int allignmentMode, int* selStart, int* selEnd)
{
	// i will draw both columns for left i will draw it at X 50 and Y 50
	// for right column it will be drawn at X = 700 and Y = 50

	// for left column
	columns[0]->draw(hdc, 50, 90 - scrollDiffY, search, searchLen, searching, allignmentMode, selStart, selEnd, pageNo, 0);

	// for right
	columns[1]->draw(hdc, 700, 90 - scrollDiffY, search, searchLen, searching, allignmentMode, selStart, selEnd, pageNo, 1);


}

bool Page::backspace()
{
	// to make sure e are not out of bounds
	if (activeColumn >= 2) {
		activeColumn = 1;
		cursorCol = 1;
	}

	if (columns[cursorCol]->backspace())
		return true;

	// if not true
	if (activeColumn <= 0)
		return false;

	cursorCol--;
	activeColumn = cursorCol;


	columns[cursorCol]->setToBottom();

	columns[cursorCol]->backspace();

	return true;
}

Point Page::getPixel(HDC hdc, int scrollDiffY, int allignmentMode)
{
	// here we will return based on the column as left column starts at X = 50 and right at X = 700
	if (cursorCol == 0) {
		return columns[cursorCol]->getPixel(hdc, 50, 90 - scrollDiffY, allignmentMode);
	}
	else {
		return columns[cursorCol]->getPixel(hdc, 700, 90 - scrollDiffY, allignmentMode);
	}
}

bool Page::moveLeft()
{
	if (columns[cursorCol]->moveLeft())
		return true;

	// if it does not return true
	if (cursorCol > 0) {
		cursorCol--;
		activeColumn = cursorCol;
		columns[cursorCol]->setToBottom();     // it goes back to the end of last column

		return true;
	}

	return false;
}

bool Page::moveRight()
{
	if (columns[cursorCol]->moveRight())
		return true;

	// if does not check for edges
	if (cursorCol < 1) {      // checking less than one so can move to right column by pressing right key
		cursorCol++;
		activeColumn = cursorCol;
		columns[cursorCol]->setToTop();   // move cursor to top of this right column
		return true;
	}

	return false;
}

bool Page::moveUp()
{
	if (columns[cursorCol]->moveUp())
		return true;

	// if it does not return true
	if (cursorCol > 0) {
		cursorCol--;
		activeColumn = cursorCol;
		columns[cursorCol]->setToBottom();     // it goes back to the end of last column

		return true;
	}

	return false;
}

bool Page::moveDown()
{
	if (columns[cursorCol]->moveDown())
		return true;

	// if does not check for edges
	if (cursorCol < 1) {   // checking less than one so can move to right column by pressing down key
		cursorCol++;
		activeColumn = cursorCol;
		columns[cursorCol]->setToTop();   // move cursor to top of this right column
		return true;
	}

	return false;
}

void Page::detectMouse(HDC hdc, int pixelX, int pixelY, int scrollDiffY, int allignmentMode)
{
	// here on the page i will check which column user is trying to access
	if (pixelX > 700) {    // means right column
		columns[1]->detectMouse(hdc, pixelX, pixelY, 700, 90 - scrollDiffY, allignmentMode);
		activeColumn = 1;
		cursorCol = 1;

	}
	else {   // means left column
		columns[0]->detectMouse(hdc, pixelX, pixelY, 50, 90 - scrollDiffY, allignmentMode);
		activeColumn = 0;
		cursorCol = 0;

	}

}

bool Page::enterPressed(wchar_t* pageBuffer)
{
	// if not means the column is full
	if (activeColumn >= 2)
		return false;


	int cursorLineBefore = columns[cursorCol]->getCursorLine();   // save cursor line at start




	// saving the variables to calculate the exact jumps
	// i will save the cursor on line
	int oldLineCursor = columns[cursorCol]->getCursorPosOnLine();
	// i will also find the index of current last character to find difference beteen both
	int charIndex = columns[cursorCol]->getCharCountOnLine();
	// now this is the difference from the cursor till the line end
	int difference = charIndex - oldLineCursor;



	wchar_t columnBuffer[1000] = { L'\0' };

	if (columns[cursorCol]->enterPressed(columnBuffer)) {
		return true;
	}



	// i will find the length of overflown buffer
	int overflownLen = 0;
	for (int i = 0; columnBuffer[i] != L'\0'; i++)
		overflownLen++;



	// if cannot be added then increase column
	int targetCol = cursorCol + 1;
	bool cursorFell = false;

	// if we are already in the active column then our cursor will fall off
	if (columns[cursorCol]->getCursorLine() >= columns[cursorCol]->getNoOfLines()) {
		cursorFell = true;

		// safely set the cursor back to bottom
		columns[cursorCol]->setToBottom();
	}





	while (columnBuffer[0] != L'\0') {

		bool againOverflow = false;
		wchar_t temp[1000] = { L'\0' };





		// first i will check if target line has crossed total no of lines
		if (targetCol >= 2) {
			// it cannot return false straightaay if it has some chopped word it must be passes to the next page
			if (columnBuffer[0] != L'\0') {

				int i = 0;
				for (i = 0; columnBuffer[i] != L'\0'; i++)
					pageBuffer[i] = columnBuffer[i];
				pageBuffer[i] = L'\0';

			}

			if (cursorFell)
				cursorCol = 2;     // means the text has moved to next page


			return false;
		}




		// adding space at the end of falling words
		if (targetCol < 2) {

			int len = 0;
			while (columnBuffer[len] != '\0')
				len++;
			columnBuffer[len++] = L' ';
			columnBuffer[len] = L'\0';  // then null terminator

		}




		// set the text at the top of next column
		columns[targetCol]->setToTop();


		// if our target column is valid we loop through the buffer and try to insert it in the column
		for (int i = 0; columnBuffer[i] != L'\0'; i++) {
			// i am making this buffer to pass to add line function so our main temp buffer does not get overwritten
			wchar_t smallBuffer[1000] = { L'\0' };




			if (!columns[targetCol]->addToColumn(columnBuffer[i], smallBuffer)) {
				againOverflow = true;

				// if this overflows i will allocate a new temp buffer to organize everthing in that i will first copy this small 
				// buffer than the temp buffer
				wchar_t newTemp[1000] = { L'\0' };
				int j;
				for (j = 0; smallBuffer[j] != '\0'; j++)
					newTemp[j] = smallBuffer[j];

				// now also copy the temp buffer here
				for (int k = 0; temp[k] != '\0'; k++)
					newTemp[j++] = temp[k];
				// add null terminator at the end
				newTemp[j] = L'\0';

				// Now i will cop this newTemp back to temp for further operations on it
				j = 0;
				for (j = 0; newTemp[j] != '\0'; j++)
					temp[j] = newTemp[j];
				temp[j] = L'\0';



			}

		}


		if (againOverflow) {

			// i will copyy this temporary buffer back to this buffer for next iteration
			// copy the temp buffer to original buffer
			int j = 0;
			for (j = 0; temp[j] != L'\0'; j++) {
				columnBuffer[j] = temp[j];
			}
			columnBuffer[j] = L'\0';

			targetCol++;
		}
		else {
			// means the buffer has fully fitted in this line
			columnBuffer[0] = L'\0';
		}


	}


	if (cursorFell) {    // means cursor has moved to the next column
		if (cursorCol < 1) {
			cursorCol++;          // increament and set it at top
			activeColumn = cursorCol;

			int exactJump = overflownLen - difference;    // this is the place here our cursor will be in next line

			if (exactJump < 0)     // safet check for negative jump
				exactJump = 0;


			columns[cursorCol]->setCursorOnLine(0, exactJump);   // also move left by one to ignore space created
		}
		else {
			return false;
		}

	}

	return true;
}











//=============================================================================================================================================================
//=============================================================================================================================================================
//=============================================================================================================================================================
//=============================================================================================================================================================


























//--------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------Document.h-------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------------------------------------------------------------

class Document {
private:
	Page** pages;
	int currentPages;
	int activePage;
	int linesPerPage;
	int charsPerLine;
	int cursorPage;
	int scrollDiffY;
	bool searching;
	int searchLen;
	wchar_t searchBuffer[100];
	int allignmentMode;
	int saveSlot;
	bool hasSelection;        // to track if anything is being selected or not
	int selectionStart[4];    // to store the selection 
public:
	// i am making public variables for statistics as i have to display these on screen
	int charsWithSpaces;
	int charsWithoutSpaces;
	int sentences;
	int words;
	float readingTime;

	Document(int lines, int chars);
	~Document();
	// functions
	bool insertCharacter(wchar_t ch);
	void draw(HDC hdc);
	bool backspace();
	Point getPixel(HDC hdc, int allignmentMode);
	int getScrollDiffY();
	int getActivePage();
	bool getSearching();
	wchar_t* getSearchBuffer();
	int getAllignmentMode();
	bool getHasSelection();
	void setAllignmentMode(int a);
	void setScrollDiffY(int d);
	void revertSearch();
	void backspaceSearch();
	void addSearchChar(wchar_t ch);
	bool moveLeft();
	bool moveRight();
	bool moveUp();
	bool moveDown();
	void detectMouse(HDC hdc, int pixelX, int pixelY, int allignmentMode);
	void saveToFile(const wchar_t* fileName);
	bool pageUp();
	bool pageDown();
	bool enterPressed();
	void statistics();
	int getSearchOcurrences();
	void triggerAutoSave();
	void markStartPoints();
	void clearSelection();
	void copySelection(HWND hwnd);
	void deleteSelection();
};







//--------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------Document.cpp-------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------------------------------------------------------------


Document::Document(int lines, int chars)
{
	pages = new Page * [1];
	pages[0] = new Page(lines, chars);
	currentPages = 1;
	activePage = 0;
	this->linesPerPage = lines;
	this->charsPerLine = chars;
	cursorPage = 0;
	scrollDiffY = 0;
	charsWithSpaces = 0;
	charsWithoutSpaces = 0;
	sentences = 0;
	words = 0;
	readingTime = 0;
	searching = false;
	searchLen = 0;
	searchBuffer[0] = L'\0';
	allignmentMode = 0;      // left alligned
	saveSlot = 1;
	hasSelection = false;
}

Document::~Document()
{
	for (int i = 0; i < currentPages; i++)
		delete pages[i];
	delete[] pages;
}

bool Document::insertCharacter(wchar_t ch)
{
	// here also make a buffer to handle page overflow
	wchar_t pageOverflow[1000] = { L'\0' };


	// saving the variables to calculate the exact jumps
	// i will save the cursor on line
	int oldLineCursor = pages[cursorPage]->getCursorPosOnLine();
	// i will also find the index of current last character to find difference beteen both
	int charIndex = pages[cursorPage]->getCharCountOnLine();
	// now this is the difference from the cursor till the line end
	int difference = charIndex - oldLineCursor;


	if (pages[cursorPage]->addToPage(ch, pageOverflow))
		return true;

	// i will find the length of overflown buffer
	int overflownLen = 0;
	for (int i = 0; pageOverflow[i] != L'\0'; i++)
		overflownLen++;      // as this is also calculating the space
	if (overflownLen > 0)
		overflownLen--;

	int targetPage = activePage + 1;
	bool cursorFell = false;

	// if is the active page then cursor is falling off
	if (pages[cursorPage]->getCursorCol() >= 2)   // as i have set cursorCol to 2 when it is changing or full
		cursorFell = true;


	while (pageOverflow[0] != L'\0') {

		bool againOverflow = false;
		wchar_t temp[1000] = { L'\0' };

		if (targetPage < currentPages) {

			if (pages[targetPage]->getColumn(0)->getLine(0)->getCurrentChar() > 0) {
				int len = 0;
				while (pageOverflow[len] != L'\0')
					len++;

				if (len > 0 && pageOverflow[len - 1] != L' ') {
					pageOverflow[len++] = L' ';
					pageOverflow[len] = L'\0';
				}

			}
		}




		// first i will check if target line has crossed total no of lines
		if (targetPage >= currentPages) {
			// if page is not there yet we create it dynamically
			Page** temp = new Page * [currentPages + 1];
			for (int i = 0; i < currentPages; i++)
				temp[i] = pages[i];
			// allocate the new page too
			temp[currentPages] = new Page(linesPerPage, charsPerLine);

			delete[] pages;

			pages = temp;

			currentPages++;
		}


		// set the text at the top of next page
		pages[targetPage]->setToTop();


		int startIndex = 0;
		if (pageOverflow[0] == L' ' && pages[targetPage]->getColumn(0)->getLine(0)->getCurrentChar() == 0)
			startIndex = 1;


		// if our target column is valid we loop through the buffer and try to insert it in the column
		for (int i = startIndex; pageOverflow[i] != L'\0'; i++) {
			// i am making this buffer to pass to add line function so our main temp buffer does not get overwritten
			wchar_t smallBuffer[1000] = { L'\0' };

			// ifcannot be added to next page so it also overflowed
			if (!pages[targetPage]->addToPage(pageOverflow[i], smallBuffer)) {
				againOverflow = true;

				// if this overflows i will allocate a new temp buffer to organize everthing in that i will first copy this small 
				// buffer than the temp buffer
				wchar_t newTemp[1000] = { L'\0' };
				int j;
				for (j = 0; smallBuffer[j] != '\0'; j++)
					newTemp[j] = smallBuffer[j];

				if (temp[0] != L'\0') {
					newTemp[j++] = L' ';
				}

				// now also copy the temp buffer here
				for (int k = 0; temp[k] != '\0'; k++)
					newTemp[j++] = temp[k];
				// add null terminator at the end
				newTemp[j] = L'\0';

				// Now i will cop this newTemp back to temp for further operations on it
				j = 0;
				for (j = 0; newTemp[j] != '\0'; j++)
					temp[j] = newTemp[j];
				temp[j] = L'\0';

				break;

			}

		}



		if (againOverflow) {

			// i will copyy this temporary buffer back to this buffer for next iteration
			// copy the temp buffer to original buffer
			int j = 0;
			for (j = 0; temp[j] != L'\0'; j++) {
				pageOverflow[j] = temp[j];
			}
			pageOverflow[j] = L'\0';

			targetPage++;   // move to next page
		}
		else {
			// means the buffer has fully fitted in this line
			pageOverflow[0] = L'\0';
		}


	}




	if (cursorFell) {    // means cursor has moved to the next column
		cursorPage++;          // increament and set it at top
		activePage = cursorPage;

		int exactJump = overflownLen - difference;

		if (exactJump < 0)
			exactJump = 0;

		pages[cursorPage]->setCursorOnLine(0, exactJump);
	}

	return true;
}

void Document::draw(HDC hdc)
{
	// now due to selection logic the method i am using to draw selection is that i have start and end points and as selection can start ahead and go 
	// backwards i need to keep a proper track of from where will i start
	// so instead of writing many if statements to compare my start and current coordinates i am using an algorithm which is called Lexicographical Ordering 
	// via scalar conversion, in this method my points will be converted into weights and i will compare the weights to make sure that which point is behind


	// first i am creating arrays to pass in the further chain
	int selStart[4] = { -1, -1, -1, -1 };
	int selEnd[4] = { -1, -1, -1, -1 };

	if (hasSelection) {

		// i will get the current ongoing end of selection
		int currEnd[4] = {
			cursorPage,
			pages[cursorPage]->getCursorCol(),
			pages[cursorPage]->getColumn(currEnd[1])->getCursorLine(),
			pages[cursorPage]->getColumn(currEnd[1])->getLine(currEnd[2])->getCursorPos() };


		// now this is the main part and what i will do is make a scaler weight of all these 4 coordinates for both
		// also without multiplying with these multiples the vectors will not be accurate so we multiply each point by a long long integar according to a scale
		// so that they can be shifted and we get accurate scalars
		long long int startWeight = (selectionStart[0] * 1000000ll) + (selectionStart[1] * 10000ll) + (selectionStart[2] * 100ll) + (selectionStart[3] * 1ll);
		long long int endWeight = (currEnd[0] * 1000000ll) + (currEnd[1] * 10000ll) + (currEnd[2] * 100ll) + (currEnd[3] * 1ll);

		// if start is before
		if (startWeight <= endWeight) {

			for (int i = 0; i < 4; i++) {
				selStart[i] = selectionStart[i];
				selEnd[i] = currEnd[i];
			}

		}
		else {

			for (int i = 0; i < 4; i++) {
				selStart[i] = currEnd[i];
				selEnd[i] = selectionStart[i];
			}

		}

	}


	pages[activePage]->draw(hdc, activePage, scrollDiffY, searchBuffer, searchLen, searching, allignmentMode, selStart, selEnd);


}

bool Document::backspace()
{
	if (pages[cursorPage]->backspace())
		return true;

	// if not go to previous page
	if (activePage <= 0)
		return false;

	cursorPage--;
	activePage = cursorPage;

	pages[cursorPage]->setToBottom();

	pages[cursorPage]->backspace();

	// also shrink the pages array
	Page** temp = new Page * [currentPages - 1];
	for (int i = 0; i < currentPages - 1; i++)
		temp[i] = pages[i];

	// delete the empty page
	delete pages[currentPages - 1];

	delete[] pages;

	pages = temp;

	currentPages--;    // decrease no of current pages as one is deleted

	return true;
}

Point Document::getPixel(HDC hdc, int allignmentMode)
{
	return pages[cursorPage]->getPixel(hdc, scrollDiffY, allignmentMode);
}

int Document::getScrollDiffY()
{
	return scrollDiffY;
}

int Document::getActivePage()
{
	return activePage;
}

bool Document::getSearching()
{
	return searching;
}

wchar_t* Document::getSearchBuffer()
{
	return searchBuffer;
}

int Document::getAllignmentMode()
{
	return allignmentMode;
}

bool Document::getHasSelection()
{
	return hasSelection;
}

void Document::setAllignmentMode(int a)
{
	allignmentMode = a;
}

void Document::setScrollDiffY(int d)
{
	this->scrollDiffY = d;
}

void Document::revertSearch()
{
	searching = !searching;
	searchLen = 0;
	searchBuffer[0] = L'\0';
}

void Document::backspaceSearch()
{
	if (searchLen > 0) {
		searchLen--;
		searchBuffer[searchLen] = L'\0';
	}
}

void Document::addSearchChar(wchar_t ch)
{
	if (searchLen < 99) {
		searchBuffer[searchLen] = ch;
		searchLen++;
		searchBuffer[searchLen] = L'\0';
	}
}


bool Document::moveLeft()
{
	if (pages[cursorPage]->moveLeft())
		return true;

	// if not we go to previous page
	if (cursorPage > 0) {
		cursorPage--;
		activePage = cursorPage;    // this will make the screen show this new page

		pages[cursorPage]->setToBottom();       // set to bottom of the prev page

		return true;
	}

	return false;
}

bool Document::moveRight()
{
	if (pages[cursorPage]->moveRight())
		return true;

	// if not we go to previous page
	if (cursorPage < currentPages - 1) {
		cursorPage++;
		activePage = cursorPage;    // this will make the screen show this new page

		pages[cursorPage]->setToTop();       // set to top of the prev page

		return true;
	}

	return false;
}

bool Document::moveUp()
{
	if (pages[cursorPage]->moveUp())
		return true;

	// if not we go to previous page
	if (cursorPage > 0) {
		cursorPage--;
		activePage = cursorPage;    // this will make the screen show this new page

		pages[cursorPage]->setToBottom();       // set to bottom of the prev page

		return true;
	}

	return false;
}

bool Document::moveDown()
{
	if (pages[cursorPage]->moveDown())
		return true;

	// if not we go to previous page
	if (cursorPage < currentPages - 1) {
		cursorPage++;
		activePage = cursorPage;    // this will make the screen show this new page

		pages[cursorPage]->setToTop();       // set to top of the prev page

		return true;
	}

	return false;
}

void Document::detectMouse(HDC hdc, int pixelX, int pixelY, int allignmentMode)
{
	// i will just handle it to active page
	pages[activePage]->detectMouse(hdc, pixelX, pixelY, scrollDiffY, allignmentMode);
}

void Document::saveToFile(const wchar_t* fileName)
{
	// first i will create the file where i need to save the text
	HANDLE sFile = CreateFileW(fileName, GENERIC_WRITE, 0, nullptr, CREATE_ALWAYS, FILE_ATTRIBUTE_NORMAL, nullptr);

	// check if we actually have file
	if (sFile == INVALID_HANDLE_VALUE)
		return;

	DWORD bytesWritten = 0;    // variable to track bytes written to file


	wchar_t newLine[] = L"\r\n";

	// now write everything to the file
	for (int i = 0; i < currentPages; i++) {

		// first i take the page
		Page* page = pages[i];

		// Now i will loop through columns
		for (int j = 0; j < 2; j++) {

			// take the column
			Column* column = page->getColumn(j);

			// now i will loop through the columns and get each line
			for (int k = 0; k <= column->getCurrentLines(); k++) {

				// take that specific line
				Line* line = column->getLine(k);

				int charCount = line->getCurrentChar();

				// take the characters from the line and pass into write file function to write text into file
				if (charCount > 0) {
					// writes into the file by taking the characters of that line and also keeping track of variable bytesWritten
					WriteFile(sFile, line->getCharacters(), charCount * sizeof(wchar_t), &bytesWritten, nullptr);
				}

				// adding line break
				WriteFile(sFile, newLine, 2 * sizeof(wchar_t), &bytesWritten, nullptr);

			}

			// adding line break between columns
			WriteFile(sFile, newLine, 2 * sizeof(wchar_t), &bytesWritten, nullptr);
		}

	}

	CloseHandle(sFile);

}

bool Document::pageUp()
{
	if (cursorPage > 0) {
		cursorPage--;
		activePage = cursorPage;

		// also set cursor to top
		pages[cursorPage]->setToTop();
		scrollDiffY = 0;            // update scroll difference to 0 to start at top 
		return true;
	}

	return false;
}

bool Document::pageDown()
{
	if (cursorPage < currentPages - 1) {
		cursorPage++;
		activePage = cursorPage;

		// also set cursor to top
		pages[cursorPage]->setToTop();
		scrollDiffY = 0;            // update scroll difference to 0 to start at top 
		return true;
	}

	return false;
}

bool Document::enterPressed()
{
	// here also make a buffer to handle page overflow
	wchar_t pageOverflow[1000] = { L'\0' };


	// saving the variables to calculate the exact jumps
	// i will save the cursor on line
	int oldLineCursor = pages[cursorPage]->getCursorPosOnLine();
	// i will also find the index of current last character to find difference beteen both
	int charIndex = pages[cursorPage]->getCharCountOnLine();
	// now this is the difference from the cursor till the line end
	int difference = charIndex - oldLineCursor;


	if (pages[cursorPage]->enterPressed(pageOverflow))
		return true;

	// i will find the length of overflown buffer
	int overflownLen = 0;
	for (int i = 0; pageOverflow[i] != L'\0'; i++)
		overflownLen++;


	int targetPage = activePage + 1;
	bool cursorFell = false;

	// if is the active page then cursor is falling off
	if (pages[cursorPage]->getCursorCol() >= 2)   // as i have set cursorCol to 2 when it is changing or full
		cursorFell = true;


	while (pageOverflow[0] != L'\0') {

		bool againOverflow = false;
		wchar_t temp[1000] = { L'\0' };

		// first i will check if target line has crossed total no of lines
		if (targetPage >= currentPages) {
			// if page is not there yet we create it dynamically
			Page** temp = new Page * [currentPages + 1];
			for (int i = 0; i < currentPages; i++)
				temp[i] = pages[i];
			// allocate the new page too
			temp[currentPages] = new Page(linesPerPage, charsPerLine);

			delete[] pages;

			pages = temp;

			currentPages++;
		}


		// set the text at the top of next page
		pages[targetPage]->setToTop();


		// if our target column is valid we loop through the buffer and try to insert it in the column
		for (int i = 0; pageOverflow[i] != L'\0'; i++) {
			// i am making this buffer to pass to add line function so our main temp buffer does not get overwritten
			wchar_t smallBuffer[1000] = { L'\0' };

			// ifcannot be added to next page so it also overflowed
			if (!pages[targetPage]->addToPage(pageOverflow[i], smallBuffer)) {
				againOverflow = true;

				// if this overflows i will allocate a new temp buffer to organize everthing in that i will first copy this small 
				// buffer than the temp buffer
				wchar_t newTemp[1000] = { L'\0' };
				int j;
				for (j = 0; smallBuffer[j] != '\0'; j++)
					newTemp[j] = smallBuffer[j];

				// now also copy the temp buffer here
				for (int k = 0; temp[k] != '\0'; k++)
					newTemp[j++] = temp[k];
				// add null terminator at the end
				newTemp[j] = L'\0';

				// Now i will cop this newTemp back to temp for further operations on it
				j = 0;
				for (j = 0; newTemp[j] != '\0'; j++)
					temp[j] = newTemp[j];
				temp[j] = L'\0';

				break;

			}

		}



		if (againOverflow) {

			// i will copyy this temporary buffer back to this buffer for next iteration
			// copy the temp buffer to original buffer
			int j = 0;
			for (j = 0; temp[j] != L'\0'; j++) {
				pageOverflow[j] = temp[j];
			}
			pageOverflow[j] = L'\0';

			targetPage++;   // move to next page
		}
		else {
			// means the buffer has fully fitted in this line
			pageOverflow[0] = L'\0';
		}


	}




	if (cursorFell) {    // means cursor has moved to the next column
		cursorPage++;          // increament and set it at top
		activePage = cursorPage;

		int exactJump = overflownLen - difference;

		if (exactJump < 0)
			exactJump = 0;

		pages[cursorPage]->setCursorOnLine(0, exactJump);
	}

	return true;
}

void Document::statistics()
{
	bool insideWord = false;
	charsWithSpaces = 0;
	charsWithoutSpaces = 0;
	sentences = 0;
	words = 0;

	// now write everything to the file
	for (int i = 0; i < currentPages; i++) {

		// first i take the page
		Page* page = pages[i];

		// Now i will loop through columns
		for (int j = 0; j < 2; j++) {

			// take the column
			Column* column = page->getColumn(j);

			// now i will loop through the columns and get each line
			for (int k = 0; k <= column->getCurrentLines(); k++) {

				// take that specific line
				Line* line = column->getLine(k);
				wchar_t* characters = line->getCharacters();
				int charCount = line->getCurrentChar();

				for (int l = 0; l < charCount; l++) {

					// for characters count with spaces
					charsWithSpaces++;

					// for characters without spaces
					if (characters[l] != L' ' && characters[l] != L'\n' && characters[l] != L'\r' && characters[l] != L'\0')
						charsWithoutSpaces++;

					// for sentences
					if (characters[l] == L'.' || characters[l] == L'!' || characters[l] == L'?')
						sentences++;

					// for words
					// i will check if it is not a space and then increament the count and use a bool to know that i am inside word
					// then when the condition becomes false i turn the bool false too
					if (characters[l] != L' ' && characters[l] != L'\n' && characters[l] != L'\r' && characters[l] != L'\0') {
						if (!insideWord) {
							words++;
							insideWord = true;
						}

					}
					else
						insideWord = false;

				}


			}


		}

	}

	readingTime = (float)words / (float)200;
}

int Document::getSearchOcurrences()
{
	int occur = 0;


	// now write everything to the file
	for (int i = 0; i < currentPages; i++) {

		// first i take the page
		Page* page = pages[i];

		// Now i will loop through columns
		for (int j = 0; j < 2; j++) {

			// take the column
			Column* column = page->getColumn(j);

			// now i will loop through the columns and get each line
			for (int k = 0; k <= column->getCurrentLines(); k++) {

				// take that specific line
				Line* line = column->getLine(k);
				wchar_t* characters = line->getCharacters();
				int charCount = line->getCurrentChar();
				int currentIndex = 0;

				while (currentIndex < charCount) {
					int result = findSearch(characters, charCount, searchBuffer, searchLen, currentIndex);

					if (result == -1) {
						break;
					}

					occur++;
					currentIndex = result + searchLen;

				}



			}


		}

	}

	return occur;
}

void Document::triggerAutoSave()
{
	wchar_t fileName[50] = { L'\0' };
	int index = 0;

	appendString(L"autoSave", fileName, index);
	appendInt(saveSlot, fileName, index);
	appendString(L".txt", fileName, index);

	saveToFile(fileName);

	fileName[index] = L'\0';

	saveSlot++;

	if (saveSlot > 10)      // if count becomes more than 10 start from 1 again
		saveSlot = 1;


}

void Document::markStartPoints()
{
	// here i will mark the current points 
	selectionStart[0] = cursorPage;
	selectionStart[1] = pages[cursorPage]->getCursorCol();
	selectionStart[2] = pages[cursorPage]->getColumn(selectionStart[1])->getCursorLine();
	selectionStart[3] = pages[cursorPage]->getColumn(selectionStart[1])->getLine(selectionStart[2])->getCursorPos();

	hasSelection = true;
}

void Document::clearSelection()
{
	hasSelection = false;
}

void Document::copySelection(HWND hwnd)
{

	if (!hasSelection)
		return;






	// now due to selection logic the method i am using to draw selection is that i have start and end points and as selection can start ahead and go 
	// backwards i need to keep a proper track of from where will i start
	// so instead of writing many if statements to compare my start and current coordinates i am using an algorithm which is called Lexicographical Ordering 
	// via scalar conversion, in this method my points will be converted into weights and i will compare the weights to make sure that which point is behind


	// first i am creating arrays to pass in the further chain
	int selStart[4] = { -1, -1, -1, -1 };
	int selEnd[4] = { -1, -1, -1, -1 };

	if (hasSelection) {

		// i will get the current ongoing end of selection
		int currEnd[4] = {
			cursorPage,
			pages[cursorPage]->getCursorCol(),
			pages[cursorPage]->getColumn(currEnd[1])->getCursorLine(),
			pages[cursorPage]->getColumn(currEnd[1])->getLine(currEnd[2])->getCursorPos() };


		// now this is the main part and what i will do is make a scaler weight of all these 4 coordinates for both
		// also without multiplying with these multiples the vectors will not be accurate so we multiply each point by a long long integar according to a scale
		// so that they can be shifted and we get accurate scalars
		long long int startWeight = (selectionStart[0] * 1000000ll) + (selectionStart[1] * 10000ll) + (selectionStart[2] * 100ll) + (selectionStart[3] * 1ll);
		long long int endWeight = (currEnd[0] * 1000000ll) + (currEnd[1] * 10000ll) + (currEnd[2] * 100ll) + (currEnd[3] * 1ll);

		// if start is before
		if (startWeight <= endWeight) {

			for (int i = 0; i < 4; i++) {
				selStart[i] = selectionStart[i];
				selEnd[i] = currEnd[i];
			}

		}
		else {

			for (int i = 0; i < 4; i++) {
				selStart[i] = currEnd[i];
				selEnd[i] = selectionStart[i];
			}

		}

	}






	// now i will allocate a large buffer in windows memory to hold the copied text using GlobalAlloc
	HGLOBAL gMemory = GlobalAlloc(GMEM_MOVEABLE, 100000 * sizeof(wchar_t));
	wchar_t* copyP = (wchar_t*)GlobalLock(gMemory);
	int index = 0;


	// now i will start to loop
	// this is the page loop
	for (int p = selStart[0]; p <= selEnd[0]; p++) {

		// if this is the selected page so we will use the selected column else we have to copy the whole page
		int startCol = ((p == selStart[0]) ? selStart[1] : 0);
		int endCol = ((p == selEnd[0]) ? selEnd[1] : 1);


		// this is column loop
		for (int c = startCol; c <= endCol; c++) {

			// now here too we will check for start and end line if we are in the start page and start col then we will select start line else start from 0
			// similarly for end too
			int startLine = ((p == selStart[0] && c == selStart[1]) ? selStart[2] : 0);
			int endLine = ((p == selEnd[0] && c == selEnd[1]) ? selEnd[2] : pages[p]->getColumn(c)->getCurrentLines());


			// this is line loop
			for (int l = startLine; l <= endLine; l++) {


				// here too i will find the characters in the same way if line is the start or end of selection use exact coordinates else whole line
				int startChar = ((p == selStart[0] && c == selStart[1] && l == selStart[2]) ? selStart[3] : 0);
				int endChar = ((p == selEnd[0] && c == selEnd[1] && l == selEnd[2]) ? selEnd[3] : pages[p]->getColumn(c)->getLine(l)->getCurrentChar());

				wchar_t* characters = pages[p]->getColumn(c)->getLine(l)->getCharacters();


				for (int ch = startChar; ch < endChar; ch++) {
					copyP[index++] = characters[ch];
				}


				// checking if this is not last line we will add a enter
				if (!(p == selEnd[0] && c == selEnd[1] && l == selEnd[2])) {
					copyP[index++] = L'\r';
					copyP[index++] = L'\n';
				}

			}


		}


	}


	// add null terminator at end and unlock this memory
	copyP[index++] = L'\0';
	GlobalUnlock(gMemory);



	// push this to windows clipboard
	if (OpenClipboard(hwnd)) {

		EmptyClipboard();
		SetClipboardData(CF_UNICODETEXT, gMemory);
		CloseClipboard();
	}


}

void Document::deleteSelection()
{

	if (!hasSelection)
		return;




	// now due to selection logic the method i am using to draw selection is that i have start and end points and as selection can start ahead and go 
	// backwards i need to keep a proper track of from where will i start
	// so instead of writing many if statements to compare my start and current coordinates i am using an algorithm which is called Lexicographical Ordering 
	// via scalar conversion, in this method my points will be converted into weights and i will compare the weights to make sure that which point is behind


	// first i am creating arrays to pass in the further chain
	int selStart[4] = { -1, -1, -1, -1 };
	int selEnd[4] = { -1, -1, -1, -1 };

	if (hasSelection) {

		// i will get the current ongoing end of selection
		int currEnd[4] = {
			cursorPage,
			pages[cursorPage]->getCursorCol(),
			pages[cursorPage]->getColumn(currEnd[1])->getCursorLine(),
			pages[cursorPage]->getColumn(currEnd[1])->getLine(currEnd[2])->getCursorPos() };


		// now this is the main part and what i will do is make a scaler weight of all these 4 coordinates for both
		// also without multiplying with these multiples the vectors will not be accurate so we multiply each point by a long long integar according to a scale
		// so that they can be shifted and we get accurate scalars
		long long int startWeight = (selectionStart[0] * 1000000ll) + (selectionStart[1] * 10000ll) + (selectionStart[2] * 100ll) + (selectionStart[3] * 1ll);
		long long int endWeight = (currEnd[0] * 1000000ll) + (currEnd[1] * 10000ll) + (currEnd[2] * 100ll) + (currEnd[3] * 1ll);

		// if start is before
		if (startWeight <= endWeight) {

			for (int i = 0; i < 4; i++) {
				selStart[i] = selectionStart[i];
				selEnd[i] = currEnd[i];
			}

		}
		else {

			for (int i = 0; i < 4; i++) {
				selStart[i] = currEnd[i];
				selEnd[i] = selectionStart[i];
			}

		}

	}





	// now i will bring my cursor at the end of current selection and press baackspace there
	cursorPage = selEnd[0];
	pages[cursorPage]->setActiveCol(selEnd[1]);
	pages[cursorPage]->getColumn(selEnd[1])->setCursorLine(selEnd[2]);
	pages[cursorPage]->getColumn(selEnd[1])->getLine(selEnd[2])->setCursorPos(selEnd[3]);




	// now i will find the weight of start and keep backspacing until my current weight becomes less or equal to this weight
	long long int startWeight = (selStart[0] * 1000000ll) + (selStart[1] * 10000ll) + (selStart[2] * 100ll) + (selStart[3] * 1ll);


	while (true) {

		int currCol = pages[cursorPage]->getCursorCol();
		int currLine = pages[cursorPage]->getColumn(currCol)->getCursorLine();
		int currChar = pages[cursorPage]->getColumn(currCol)->getLine(currLine)->getCursorPos();

		long long int currentWeight = (cursorPage * 1000000ll) + (currCol * 10000ll) + (currLine * 100ll) + (currChar * 1ll);

		if (currentWeight <= startWeight)
			break;

		backspace();


	}


	// turn off selection
	clearSelection();


}









//=============================================================================================================================================================
//=============================================================================================================================================================
//=============================================================================================================================================================
//=============================================================================================================================================================



























//--------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------TabsManager.h-------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------------------------------------------------------------





class TabsManager {
private:
    Document** docs;
    int totalTabs;
    int activeTab;
    int lines;
    int characters;
public:
    // also create search record instance here in public
    SearchHistory history[5];
    int historyCount;
    TabsManager(int lines, int characters);
    ~TabsManager();
    int getActiveTab();
    int getTotalTabs();
    Document* getActiveDocument();
    bool newTab();
    void nextTab();
    void prevTab();
    void saveTab(const wchar_t* fileName);
    void closeTab();
    void addSearch(const wchar_t* word, int count);
};







//--------------------------------------------------------------------------------------------------------------------------------------------------------------
//-------------------------------------------------------------------TabsManager.cpp-------------------------------------------------------------------------------------
//--------------------------------------------------------------------------------------------------------------------------------------------------------------


TabsManager::TabsManager(int lines, int characters)
{
    docs = new Document * [10];
    for (int i = 0; i < 10; i++)
        docs[i] = nullptr;
    this->lines = lines;
    this->characters = characters;
    activeTab = 0;
    totalTabs = 1;
    docs[totalTabs - 1] = new Document(this->lines, this->characters);
    historyCount = 0;
}

TabsManager::~TabsManager()
{
    for (int i = 0; i < totalTabs; i++)
        delete docs[i];
    delete[] docs;
}

int TabsManager::getActiveTab()
{
    return activeTab;
}

int TabsManager::getTotalTabs()
{
    return totalTabs;
}

Document* TabsManager::getActiveDocument()
{
    return docs[activeTab];
}

bool TabsManager::newTab()
{
    if (totalTabs < 10) {
        docs[totalTabs] = new Document(lines, characters);
        totalTabs++;
        activeTab = totalTabs - 1;
        return true;
    }

    return false;
}

void TabsManager::nextTab()
{
    if (activeTab < totalTabs - 1) {
        activeTab++;       // increament onl if at last
    }
    else {
        activeTab = 0;      // if on last tab start again from 0
    }
}

void TabsManager::prevTab()
{
    if (activeTab > 0) {
        activeTab--;         // if there is space backwards keep decreasing
    }
    else {
        activeTab = totalTabs - 1;       // if on first tab go to last tab
    }
}

void TabsManager::saveTab(const wchar_t* fileName)
{
    docs[activeTab]->saveToFile(fileName);
}

void TabsManager::closeTab()
{
    if (totalTabs <= 1) {
        delete docs[activeTab];
        docs[activeTab] = new Document(lines, characters);
        return;
    }

    // delete the currently active tab
    delete docs[activeTab];

    // bring the docs ahead of it backwards
    if (activeTab < totalTabs - 1) {
        for (int i = activeTab; i < totalTabs - 1; i++) {
            docs[i] = docs[i + 1];     // bring all docs back
        }
    }
    else {    // this means the last tab was deleted and it was the active tab
        activeTab--;
    }

    // also decrease total tabs
    totalTabs--;

    if (activeTab >= totalTabs) {
        activeTab = totalTabs - 1;
    }
}

void TabsManager::addSearch(const wchar_t* word, int count)
{
    // first shift all existing searches down by one to fit the added on top
    for (int i = 4; i > 0; i--) {

        history[i].count = history[i - 1].count;

        int j = 0;
        for (j = 0; history[i - 1].word[j] != L'\0'; j++)
            history[i].word[j] = history[i - 1].word[j];

        history[i].word[j] = L'\0';
    }

    // on top insert new search item
    history[0].count = count;

    int j = 0;
    for (j = 0; word[j] != L'\0'; j++)
        history[0].word[j] = word[j];

    history[0].word[j] = L'\0';


    if (historyCount < 5)
        historyCount++;

}










//=============================================================================================================================================================
//=============================================================================================================================================================
//=============================================================================================================================================================
//=============================================================================================================================================================



