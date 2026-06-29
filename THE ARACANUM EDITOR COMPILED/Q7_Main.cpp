#include <windows.h>
#include"Q7_Submission.h"




//---------------------------------------------------------------Global Variables------------------------------------------------------------------------------------------------------------


TabsManager* manager;

bool startupMenu = true;
int currentState = 0;                 // 0 for lines input and 1 for characters input

// default lines are set to 20
wchar_t lineInput[10] = L"20";
int lineLen = 2;

// default characters are set to 40
wchar_t charInput[10] = L"30";
int charLen = 2;


//----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------






LRESULT CALLBACK WndProc(HWND hwnd, UINT msg, WPARAM wParam, LPARAM lParam) {
    switch (msg) {
    case WM_CREATE: {
        // here i create a timer that will end every 60 seconds
        SetTimer(hwnd, 1, 60000, nullptr);
        return 0;
    }
    case WM_TIMER: {
        if (startupMenu)
            return 0;

        if (wParam == 1)   // check if this is our timer Id
            manager->getActiveDocument()->triggerAutoSave();
        return 0;
    }
    case WM_LBUTTONDOWN: {

        if (startupMenu)
            return 0;

        // first i would get the x and  coordinates of mouse click in the lparam variable
        int mouseX = LOWORD(lParam);          // rips bottom part of data to give X coordinate
        int mouseY = HIWORD(lParam);          // rips upper part for Y coordinate

        // PAINTSTRUCT ps; 
        HDC hdc = GetDC(hwnd);   // writing according to the decvice context

        HFONT font = CreateFont(28, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Consolas");    // this creates a font for me to use to draw my object

        SelectObject(hdc, font);

        manager->getActiveDocument()->detectMouse(hdc, mouseX, mouseY, manager->getActiveDocument()->getAllignmentMode());     // passing the hdc object and mouse coordinates to function

        // also marking the start points of the selection if user is trying to select something
        manager->getActiveDocument()->markStartPoints();

        DeleteObject(font);
        ReleaseDC(hwnd, hdc);
        InvalidateRect(hwnd, nullptr, false);
        return 0;

    }
    case WM_MOUSEMOVE: {
        // return if startup menu
        if (startupMenu)
            return 0;

        // check if button is being held
        if (wParam & MK_LBUTTON) {

            // i will get the mouse points and detect mouse to move the cursor with the selection too
            int mouseX = LOWORD(lParam);
            int mouseY = HIWORD(lParam);

            HDC hdc = GetDC(hwnd);

            HFONT font = CreateFont(28, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Consolas");
            SelectObject(hdc, font);

            // also move the cursor
            manager->getActiveDocument()->detectMouse(hdc, mouseX, mouseY, manager->getActiveDocument()->getAllignmentMode());

            DeleteObject(font);
            ReleaseDC(hwnd, hdc);

            // redraw screen
            InvalidateRect(hwnd, nullptr, false);


        }

        return 0;
    }
    case WM_RBUTTONDOWN: {
        // do not let it open on startup menu
        if (startupMenu)
            return 0;

        // now first i will get the mouse coordinates
        int mouseX = LOWORD(lParam);
        int mouseY = HIWORD(lParam);

        // now i will create the menu using these coordinates
        HMENU mouseMenu = CreatePopupMenu();


        AppendMenuW(mouseMenu, MF_STRING, 102, L"Copy Text");
        AppendMenuW(mouseMenu, MF_STRING, 103, L"Cut Text");
        AppendMenuW(mouseMenu, MF_STRING, 101, L"Paste Text");
        AppendMenuW(mouseMenu, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(mouseMenu, MF_STRING, 104, L"Allign: Left");
        AppendMenuW(mouseMenu, MF_STRING, 105, L"Allign: Centre");
        AppendMenuW(mouseMenu, MF_STRING, 106, L"Allign: Right");
        AppendMenuW(mouseMenu, MF_STRING, 107, L"Allign: Justified");
        AppendMenuW(mouseMenu, MF_SEPARATOR, 0, nullptr);
        AppendMenuW(mouseMenu, MF_STRING, 108, L"Toggle Search");





        // now i will get the clicked button and then through if statements i will perform that operation
        int clickedButton = TrackPopupMenu(mouseMenu, TPM_RETURNCMD | TPM_NONOTIFY, mouseX, mouseY, 0, hwnd, nullptr);






        if (clickedButton == 101) {
            // get access to the windows clipboard
            if (OpenClipboard(hwnd)) {

                // Now get that clipboard data
                HANDLE handleData = GetClipboardData(CF_UNICODETEXT);

                if (handleData != nullptr) {
                    // lock the memory we are currently looking at and save it as wchar_t by casting it
                    wchar_t* text = (wchar_t*)GlobalLock(handleData);

                    if (text != nullptr) {

                        for (int i = 0; text[i] != L'\0'; i++) {

                            if (text[i] == L'\r') {            // ignore these kind of hidden returns
                                continue;
                            }
                            if (text[i] == L'\n') {          // will add enter to go to next line
                                manager->getActiveDocument()->insertCharacter(L' ');
                                continue;
                            }

                            manager->getActiveDocument()->insertCharacter(text[i]);
                        }

                        // now i will unlock the locked data
                        GlobalUnlock(handleData);
                    }
                }

                // also close the clipboard
                CloseClipboard();

            }
        }
        else if (clickedButton == 102) {
            manager->getActiveDocument()->copySelection(hwnd);
            InvalidateRect(hwnd, nullptr, false);
        }
        else if (clickedButton == 103) {
            manager->getActiveDocument()->copySelection(hwnd);
            manager->getActiveDocument()->deleteSelection();
            InvalidateRect(hwnd, nullptr, false);
        }
        else if (clickedButton == 104) {
            manager->getActiveDocument()->setAllignmentMode(0);
        }
        else if (clickedButton == 105) {
            manager->getActiveDocument()->setAllignmentMode(1);
        }
        else if (clickedButton == 106) {
            manager->getActiveDocument()->setAllignmentMode(2);
        }
        else if (clickedButton == 107) {
            manager->getActiveDocument()->setAllignmentMode(3);
        }
        else if (clickedButton == 108) {
            manager->getActiveDocument()->revertSearch();
        }




    }
    case WM_KEYDOWN: {                // to detect other keys such as backspace and enter from keyboard


        if (startupMenu) {

            if (wParam == VK_UP || wParam == VK_DOWN) {
                currentState = (currentState == 0) ? 1 : 0;       // toggle the currretn state
            }
            else if (wParam == VK_BACK) {
                if (currentState == 0 && lineLen > 0) {
                    lineLen--;
                    lineInput[lineLen] = L'\0';
                }
                else if (currentState == 1 && charLen > 0) {
                    charLen--;
                    charInput[charLen] = L'\0';
                }
            }
            else if (wParam == VK_RETURN) {        // to procede with the current lines
                int lines = stringToInt(lineInput);
                int characters = stringToInt(charInput);

                // default settings
                if (lines <= 0)
                    lines = 20;
                if (characters <= 0)
                    characters = 40;

                manager = new TabsManager(lines, characters);
                startupMenu = false;
            }

            InvalidateRect(hwnd, nullptr, false);
            return 0;
        }



        // 0x8000 here is a mask as GetKeyState returns a 16 bit value so we check MSB, if it is 1 it means it is pressed
        bool controlPressed = GetKeyState(VK_CONTROL) & 0x8000;
        bool shiftPressed = GetKeyState(VK_SHIFT) & 0x8000;


        // for cutting text
        if (wParam == 'X' && controlPressed) {
            manager->getActiveDocument()->copySelection(hwnd);
            manager->getActiveDocument()->deleteSelection();
            InvalidateRect(hwnd, nullptr, false);
            return 0;
        }
        // for copying text
        if (wParam == 'C' && controlPressed) {
            manager->getActiveDocument()->copySelection(hwnd);
            InvalidateRect(hwnd, nullptr, false);
            return 0;
        }
        // for left alligned
        if (wParam == 'L' && controlPressed) {
            manager->getActiveDocument()->setAllignmentMode(0);
            InvalidateRect(hwnd, nullptr, false);
            return 0;
        }
        // for centre alligned
        if (wParam == 'E' && controlPressed) {
            manager->getActiveDocument()->setAllignmentMode(1);
            InvalidateRect(hwnd, nullptr, false);
            return 0;
        }
        // for right alligned
        if (wParam == 'R' && controlPressed) {
            manager->getActiveDocument()->setAllignmentMode(2);
            InvalidateRect(hwnd, nullptr, false);
            return 0;
        }
        // for justified allignment
        if (wParam == 'J' && controlPressed) {
            manager->getActiveDocument()->setAllignmentMode(3);
            InvalidateRect(hwnd, nullptr, false);
            return 0;
        }
        // for search
        if (wParam == 'F' && controlPressed) {
            // invert the searching bool

            manager->getActiveDocument()->revertSearch();

            InvalidateRect(hwnd, nullptr, false);
            return 0;
        }
        // for previous tab
        if (wParam == VK_TAB && controlPressed && shiftPressed) {
            manager->prevTab();
            InvalidateRect(hwnd, nullptr, false);
            return 0;
        }
        // to move to next tab
        if (wParam == VK_TAB && controlPressed && !shiftPressed) {
            manager->nextTab();
            InvalidateRect(hwnd, nullptr, false);
            return 0;
        }
        // for new tab
        if (wParam == 'N' && controlPressed) {
            manager->newTab();
            InvalidateRect(hwnd, nullptr, false);
            return 0;
        }
        // for closing a tab  "ctrl + W"
        if (wParam == 'W' && controlPressed) {
            manager->closeTab();
            InvalidateRect(hwnd, nullptr, false);
            return 0;
        }
        // to save current tab
        if (wParam == 'S' && controlPressed) {
            manager->saveTab(L"newfile.txt");
            InvalidateRect(hwnd, nullptr, false);
            return 0;
        }
        // this check for V and the state for control key
        if (wParam == 'V' && controlPressed) {
            // get access to the windows clipboard
            if (OpenClipboard(hwnd)) {

                // Now get that clipboard data
                HANDLE handleData = GetClipboardData(CF_UNICODETEXT);

                if (handleData != nullptr) {
                    // lock the memory we are currently looking at and save it as wchar_t by casting it
                    wchar_t* text = (wchar_t*)GlobalLock(handleData);

                    if (text != nullptr) {

                        for (int i = 0; text[i] != L'\0'; i++) {

                            if (text[i] == L'\r') {            // ignore these kind of hidden returns
                                continue;
                            }
                            if (text[i] == L'\n') {          // will add enter to go to next line
                                manager->getActiveDocument()->insertCharacter(L' ');
                                continue;
                            }

                            manager->getActiveDocument()->insertCharacter(text[i]);
                        }

                        // now i will unlock the locked data
                        GlobalUnlock(handleData);
                    }
                }

                // also close the clipboard
                CloseClipboard();

            }

            InvalidateRect(hwnd, nullptr, false);
            return 0;

        }
        if (wParam == VK_BACK) {
            if (manager->getActiveDocument()->getHasSelection())
                manager->getActiveDocument()->deleteSelection();

            else if (manager->getActiveDocument()->getSearching()) {
                manager->getActiveDocument()->backspaceSearch();
            }
            else {
                manager->getActiveDocument()->backspace();
            }


            InvalidateRect(hwnd, nullptr, false);
            return 0;
        }
        if (wParam == VK_DOWN) {
            // also un select selection if pressed
            manager->getActiveDocument()->clearSelection();
            manager->getActiveDocument()->moveDown();
            InvalidateRect(hwnd, nullptr, false);
            return 0;
        }
        if (wParam == VK_UP) {
            // also un select selection if pressed
            manager->getActiveDocument()->clearSelection();
            manager->getActiveDocument()->moveUp();
            InvalidateRect(hwnd, nullptr, false);
            return 0;
        }
        if (wParam == VK_RIGHT) {
            // also un select selection if pressed
            manager->getActiveDocument()->clearSelection();
            manager->getActiveDocument()->moveRight();
            InvalidateRect(hwnd, nullptr, false);
            return 0;
        }
        if (wParam == VK_LEFT) {
            // also un select selection if pressed
            manager->getActiveDocument()->clearSelection();
            manager->getActiveDocument()->moveLeft();
            InvalidateRect(hwnd, nullptr, false);
            return 0;
        }
        if (wParam == VK_NEXT) {
            // also un select selection if pressed
            manager->getActiveDocument()->clearSelection();
            manager->getActiveDocument()->pageDown();
            InvalidateRect(hwnd, nullptr, false);
            return 0;
        }
        if (wParam == VK_PRIOR) {
            // also un select selection if pressed
            manager->getActiveDocument()->clearSelection();
            manager->getActiveDocument()->pageUp();
            InvalidateRect(hwnd, nullptr, false);
            return 0;
        }
        if (wParam == VK_RETURN) {

            Document* active = manager->getActiveDocument();

            // if the user presses enter while searching i will save this search result
            if (active->getSearching()) {
                manager->addSearch(active->getSearchBuffer(), active->getSearchOcurrences());

                // also revert the search
                active->revertSearch();

                InvalidateRect(hwnd, nullptr, false);
                return 0;
            }



            active->enterPressed();
            InvalidateRect(hwnd, nullptr, false);
            return 0;
        }


        break;
    }
    case WM_CHAR: {         // to take the entered character and output to screen
        if (startupMenu) {

            if (wParam >= '0' && wParam <= '9') {
                // i have forced the user to enter a 2 digit character
                if (currentState == 0 && lineLen < 2) {
                    lineInput[lineLen++] = (wchar_t)wParam;
                    lineInput[lineLen] = L'\0';
                }
                else if (currentState == 1 && charLen < 2) {
                    charInput[charLen++] = (wchar_t)wParam;
                    charInput[charLen] = L'\0';
                }

                InvalidateRect(hwnd, nullptr, false);
            }

            return 0;
        }






        if (wParam >= 32) {


            // also delete select selection if pressed
            if (manager->getActiveDocument()->getHasSelection()) {
                manager->getActiveDocument()->deleteSelection();
            }



            Document* active = manager->getActiveDocument();

            if (active->getSearching()) {
                active->addSearchChar((wchar_t)wParam);
            }
            else {
                active->insertCharacter((wchar_t)wParam);
            }


            InvalidateRect(hwnd, nullptr, false);
            return 0;
        }
        break;
    }
    case WM_PAINT: {
        PAINTSTRUCT ps;
        HDC hdc = BeginPaint(hwnd, &ps);

        RECT rect;
        GetClientRect(hwnd, &rect);

        HBRUSH bgBrush;
        if (startupMenu) {
            bgBrush = CreateSolidBrush(RGB(20, 20, 22));
        }
        else
            bgBrush = CreateSolidBrush(RGB(255, 255, 255));

        FillRect(hdc, &rect, bgBrush);
        DeleteObject(bgBrush);




        //-------------------------------------------------------------------------------------------------------------------------
        // here i will first draw the start up menu to select the lines and characters 
        if (startupMenu) {

            SetBkMode(hdc, TRANSPARENT);
            // now make a font for this
            HFONT startupFont = CreateFont(28, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");

            HFONT oldFont = (HFONT)SelectObject(hdc, startupFont);      // select the object and also save the old font



            // title
            SetTextColor(hdc, RGB(245, 245, 245));
            // first i will output the title on the top, i have hard coded title string and its length
            TextOutW(hdc, rect.right / 2 - 200, rect.bottom / 2 - 150, L"THE ARACANUM EDITOR SETUP", 25);



            // i would first draw the prompt to enter lines and make it red if the line is currently being selected
            if (currentState == 0)
                SetTextColor(hdc, RGB(255, 255, 255));            // make red if active
            else
                SetTextColor(hdc, RGB(90, 90, 95));
            TextOutW(hdc, rect.right / 2 - 200, rect.bottom / 2 - 50, L"Lines Per Column:", 17);
            TextOutW(hdc, rect.right / 2 + 30, rect.bottom / 2 - 50, lineInput, lineLen);
            // also draw a fake cursor at the end if this is currently active
            if (currentState == 0)
                TextOutW(hdc, rect.right / 2 + 30 + (lineLen * 15), rect.bottom / 2 - 50, L"_", 1);




            // i would now draw to take characters input and make it red if the line is currently being selected
            if (currentState == 1)
                SetTextColor(hdc, RGB(255, 255, 255));            // make red if active
            else
                SetTextColor(hdc, RGB(90, 90, 95));
            TextOutW(hdc, rect.right / 2 - 200, rect.bottom / 2, L"Characters Per Column:", 20);
            TextOutW(hdc, rect.right / 2 + 30, rect.bottom / 2, charInput, charLen);
            // also draw a fake cursor at the end if this is currently active
            if (currentState == 0)
                TextOutW(hdc, rect.right / 2 + 30 + (charLen * 15), rect.bottom / 2, L"_", 1);


            SetTextColor(hdc, RGB(120, 120, 125));

            TextOutW(hdc, rect.right / 2 - 250, rect.bottom / 2 + 100, L"Press UP/DOWN to Switch Selection, ENTER to Launch.", 50);

            SelectObject(hdc, oldFont);
            DeleteObject(startupFont);

            EndPaint(hwnd, &ps);

            return 0;



        }

        //-----------------------------------------------------------------------------------------------------------------------------------------------------------------------------------



        HFONT font = CreateFont(28, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Consolas");
        SelectObject(hdc, font);

        // here i will declare the pixel height of my top and bottom status bar of the page
        int topBar = 80;
        int bottomBar = 30;

        // now get the active document currrently
        Document* activeDoc = manager->getActiveDocument();
        // also get where the cursor is after currently scrolling
        int currentScroll = activeDoc->getScrollDiffY();

        // now i will get the current pixel point on m screen for comparsion
        Point P = activeDoc->getPixel(hdc, activeDoc->getAllignmentMode());
        bool scrolling = false;

        // now first i will check if the user is trying to scroll up
        if (P.y < topBar) {          // if the upper part of my cursor is going behind the height pixel of top bar
            currentScroll -= (topBar - P.y);         // i decrease the current Scroll by the difference of how much behind it has gone
            scrolling = true;         // and scrolling becomes true
        }
        // now i will check if the bottom part of my cursor has moved ahead of the bottom of my page minus the height of bottom status bar
        else if ((P.y + 30) > (rect.bottom - bottomBar)) {
            currentScroll += (P.y + 30 - (rect.bottom - bottomBar));    // increase current scroll by the difference of bottom of cursor and bottom after substracting the bar height
            scrolling = true;            // scrolling becomes true
        }

        // if we have scrolled we will update the scroll variable in the document class
        if (scrolling) {
            activeDoc->setScrollDiffY(currentScroll);
            // now after this update pixel position is also chamged so i will also get it
            P = activeDoc->getPixel(hdc, activeDoc->getAllignmentMode());
        }




        SetBkMode(hdc, TRANSPARENT);
        SetTextColor(hdc, RGB(0, 0, 0));







        //--------------------------------------------------------------------------------------------------------------------------------------------------------------------------------------





        activeDoc->draw(hdc);



        HFONT statsFont = CreateFont(28, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
            DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
            CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");

        HFONT oldFont = (HFONT)SelectObject(hdc, statsFont);      // select the object and also save the old font





        // now after drawing the active document i would first draw the fixed top and bottom bars so they overwrite it
        HBRUSH barsBrush = CreateSolidBrush(RGB(200, 200, 200));
        RECT topBarRect = { 0,0,rect.right,topBar };    // create a seperate rectangle on screen for both top and bottom bars
        FillRect(hdc, &topBarRect, barsBrush);

        RECT bottomBarRect = { 0,rect.bottom - bottomBar,rect.right,rect.bottom };    // create a seperate rectangle on screen for both top and bottom bars
        FillRect(hdc, &bottomBarRect, barsBrush);
        DeleteObject(barsBrush);


        // also drawing the current page on the bottom buffer of screen
        int currentPage = activeDoc->getActivePage() + 1;
        wchar_t buffer[30];

        makePageNo(currentPage, buffer);
        WriteToBottomBar(hdc, bottomBarRect, buffer, 1);      // allign page no to centre




        // now i would draw the statistics panel
        activeDoc->statistics();
        wchar_t statsBuffer[250] = { L'\0' };
        int idx = 0;

        appendString(L"Words: ", statsBuffer, idx);
        appendInt(activeDoc->words, statsBuffer, idx);

        appendString(L" | Chars: ", statsBuffer, idx);
        appendInt(activeDoc->charsWithSpaces, statsBuffer, idx);

        appendString(L" | (Without Spaces): ", statsBuffer, idx);
        appendInt(activeDoc->charsWithoutSpaces, statsBuffer, idx);

        appendString(L" | Sentences: ", statsBuffer, idx);
        appendInt(activeDoc->sentences, statsBuffer, idx);

        appendString(L" | Read Time(mins): ", statsBuffer, idx);
        int intPart = activeDoc->readingTime;
        appendInt(intPart, statsBuffer, idx);
        appendString(L".", statsBuffer, idx);
        float remainder = activeDoc->readingTime - intPart;
        int floatPart = (int)(remainder * 100.0f);
        if (floatPart < 10)
            appendString(L"0", statsBuffer, idx);
        appendInt(floatPart, statsBuffer, idx);

        SIZE statsSize;
        GetTextExtentPoint32W(hdc, statsBuffer, idx, &statsSize);

        int startX = (rect.right - statsSize.cx) / 2;
        int startY = (topBar / 2) - (statsSize.cy / 2);

        TextOutW(hdc, startX, startY, statsBuffer, idx);


        // to draw the document no on screen 
        int currentDoc = manager->getActiveTab() + 1;       // +1 for number to be printed
        int totalDoc = manager->getTotalTabs();
        wchar_t bufferDoc[30] = { L'\0' };

        makeDocString(currentDoc, totalDoc, bufferDoc);
        WriteToBottomBar(hdc, bottomBarRect, bufferDoc, 0);         // 0 to allign the text to left side of page


        // to draw the current allignment
        wchar_t allignmentBuffer[50] = { L'\0' };
        int allignment = manager->getActiveDocument()->getAllignmentMode();
        int ind = 0;
        if (allignment == 0)
            appendString(L"Allignment: Left", allignmentBuffer, ind);
        else if (allignment == 1)
            appendString(L"Allignment: Centre", allignmentBuffer, ind);
        else if (allignment == 2)
            appendString(L"Allignment: Right", allignmentBuffer, ind);
        else if (allignment == 3)
            appendString(L"Allignment: Justified", allignmentBuffer, ind);

        WriteToBottomBar(hdc, bottomBarRect, allignmentBuffer, 2);         // 2 will right allign it



        // now before drawing caret i again select the old font
        SelectObject(hdc, oldFont);
        DeleteObject(statsFont);


        //-----------------------------------------------------------------------------------------------------------


        // Here i will check for searching and draw a small box on the side where the user will type for the text they want to find in my document
        if (activeDoc->getSearching()) {

            // i will draw a new rectangle box
            RECT searchHistoryScreen = { rect.right - 350, rect.bottom - bottomBar - 60, rect.right - 20, rect.bottom - bottomBar - 10 };

            // create a brush for it too 
            HBRUSH searchBG = CreateSolidBrush(RGB(250, 250, 250));
            FillRect(hdc, &searchHistoryScreen, searchBG);
            DeleteObject(searchBG);

            // Also draw a border around it
            HPEN borderPen = CreatePen(PS_SOLID, 2, RGB(100, 100, 100));
            HPEN oldPen = (HPEN)SelectObject(hdc, borderPen);
            MoveToEx(hdc, searchHistoryScreen.left, searchHistoryScreen.top, nullptr);
            LineTo(hdc, searchHistoryScreen.right, searchHistoryScreen.top);
            LineTo(hdc, searchHistoryScreen.right, searchHistoryScreen.top);
            LineTo(hdc, searchHistoryScreen.right, searchHistoryScreen.bottom);
            LineTo(hdc, searchHistoryScreen.left, searchHistoryScreen.bottom);
            LineTo(hdc, searchHistoryScreen.left, searchHistoryScreen.top);
            SelectObject(hdc, oldPen);
            DeleteObject(borderPen);

            // now to display the searched item
            wchar_t displaySearch[150] = { L'\0' };
            int idx = 0;
            // using my append string helper i will add text
            appendString(L"Find: ", displaySearch, idx);
            appendString(activeDoc->getSearchBuffer(), displaySearch, idx);
            appendString(L"_", displaySearch, idx);


            HFONT searchFont = CreateFont(28, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");

            HFONT oldFont = (HFONT)SelectObject(hdc, searchFont);      // select the object and also save the old font

            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, RGB(0, 0, 0));
            TextOutW(hdc, searchHistoryScreen.left + 15, searchHistoryScreen.top + 15, displaySearch, idx);

            // select old font again
            SelectObject(hdc, oldFont);
            DeleteObject(searchFont);

        }







        //-----------------------------------------------------------------------------------------------------------


        // Here i will check for searching and draw a small box on the side where the user will type for the text they want to find in my document
        if (activeDoc->getSearching() && manager->historyCount > 0) {

            int height = 10 + manager->historyCount * 25;    // give it length according to the number of search history

            // i will draw a new rectangle box
            RECT searchHistoryScreen = { rect.right - 350, rect.bottom - bottomBar - 60 - height, rect.right - 20, rect.bottom - bottomBar - 60 };

            // create a brush for it too 
            HBRUSH histBG = CreateSolidBrush(RGB(250, 250, 250));
            FillRect(hdc, &searchHistoryScreen, histBG);
            DeleteObject(histBG);

            // Also draw a border around it
            HPEN borderPen = CreatePen(PS_SOLID, 2, RGB(100, 100, 100));
            HPEN oldPen = (HPEN)SelectObject(hdc, borderPen);
            MoveToEx(hdc, searchHistoryScreen.left, searchHistoryScreen.top, nullptr);
            LineTo(hdc, searchHistoryScreen.right, searchHistoryScreen.top);
            LineTo(hdc, searchHistoryScreen.right, searchHistoryScreen.top);
            LineTo(hdc, searchHistoryScreen.right, searchHistoryScreen.bottom);
            LineTo(hdc, searchHistoryScreen.left, searchHistoryScreen.bottom);
            LineTo(hdc, searchHistoryScreen.left, searchHistoryScreen.top);
            SelectObject(hdc, oldPen);
            DeleteObject(borderPen);



            HFONT searchFont = CreateFont(20, 0, 0, 0, FW_BOLD, FALSE, FALSE, FALSE,
                DEFAULT_CHARSET, OUT_DEFAULT_PRECIS, CLIP_DEFAULT_PRECIS,
                CLEARTYPE_QUALITY, DEFAULT_PITCH, L"Segoe UI");

            HFONT oldFont = (HFONT)SelectObject(hdc, searchFont);      // select the object and also save the old font

            SetBkMode(hdc, TRANSPARENT);
            SetTextColor(hdc, RGB(0, 0, 0));

            // now print the history line by line
            for (int i = 0; i < manager->historyCount; i++) {

                wchar_t historyBuffer[150] = { L'\0' };
                int index = 0;

                appendString(manager->history[i].word, historyBuffer, index);
                appendString(L" (Occurrences: ", historyBuffer, index);
                if (manager->history[i].count == 0)
                    appendString(L"0", historyBuffer, index);
                else
                    appendInt(manager->history[i].count, historyBuffer, index);
                appendString(L")", historyBuffer, index);

                int lenY = searchHistoryScreen.top + 10 + (i * 25);     // for placement at perfect place

                TextOutW(hdc, searchHistoryScreen.left + 15, lenY, historyBuffer, index);
            }



            // select old font again
            SelectObject(hdc, oldFont);
            DeleteObject(searchFont);

        }









        CreateCaret(hwnd, nullptr, 2, 28);       // making a cursor of this width and height
        SetCaretPos(P.x, P.y);             // set on current pixel
        ShowCaret(hwnd);                 // and draw to blink it

        DeleteObject(font);
        EndPaint(hwnd, &ps);

        return 0;
        break;
    }
    case WM_DESTROY:
        PostQuitMessage(0);
        return 0;
        break;
    }
    return DefWindowProc(hwnd, msg, wParam, lParam);
}

int WINAPI WinMain(HINSTANCE hInstance, HINSTANCE hPrevInstance, LPSTR lpCmdLine, int nCmdShow) {
    const wchar_t CLASS_NAME[] = L"FastianWindow";

    WNDCLASSW wc = {};
    wc.lpfnWndProc = WndProc;
    wc.hInstance = hInstance;
    wc.lpszClassName = CLASS_NAME;
    wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1);
    wc.hCursor = LoadCursor(NULL, IDC_ARROW);

    RegisterClassW(&wc);

    HWND hwnd = CreateWindowExW(
        0,
        CLASS_NAME,
        L"Blackwood & Hargrove",
        WS_OVERLAPPEDWINDOW,
        CW_USEDEFAULT, CW_USEDEFAULT, 1440, 720,
        NULL, NULL, hInstance, NULL
    );

    if (!hwnd) return 0;

    ShowWindow(hwnd, SW_SHOWMAXIMIZED);
    UpdateWindow(hwnd);

    MSG msg = {};
    while (GetMessage(&msg, NULL, 0, 0)) {
        TranslateMessage(&msg);
        DispatchMessage(&msg);
    }

    return 0;
}