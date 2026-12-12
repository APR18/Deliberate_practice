#include<iostream>
#include<Windows.h>
#include<thread>
#include<stdio.h>
#include<chrono>
#include<vector>
using namespace std;

int fieldWidth = 12;
int fieldHeight = 18;


int screenWidth = 120;		//cmd size
int screenHeight = 30;

unsigned char* playingField;
wstring Tetromino[7];

int Rotate(int px, int py, int r)
{
	int pi = 0;
	switch (r % 4)
	{
	case 0:	pi =  py * 4 + px;
		break;
	case 1: pi = 12 + py - (4 * px);
		break;
	case 2: pi = 15 - (4 * py) - px;
		break;
	case 3: pi = 3 - py + (4 * px);
		break;
	}
	return pi;
}

bool DoesPieceFit(int tetrominoPiece, int posX, int posY, int rotation)
{
	for(int x = 0; x < 4 ; x++)
		for (int y = 0; y < 4; y++)
		{
			int tetroPos = Rotate(x, y, rotation);
			int pFieldPos = (posY + y) * fieldWidth + (posX + x);

			if (posX + x >= 0 && posX + x < fieldWidth)
				if (posY + y >= 0 && posY + y < fieldHeight)
				{
					if (Tetromino[tetrominoPiece][tetroPos] == L'x' && playingField[pFieldPos] != 0)
						return false;
				}
			
		}
	return true;
}
int main()
{
	Tetromino[0].append(L"..x.");
	Tetromino[0].append(L"..x.");
	Tetromino[0].append(L"..x.");
	Tetromino[0].append(L"..x.");

	Tetromino[1].append(L"..x.");
	Tetromino[1].append(L".xx.");
	Tetromino[1].append(L".x..");
	Tetromino[1].append(L"....");

	Tetromino[2].append(L".x..");
	Tetromino[2].append(L".xx.");
	Tetromino[2].append(L"..x.");
	Tetromino[2].append(L"....");

	Tetromino[3].append(L"....");
	Tetromino[3].append(L".xx.");
	Tetromino[3].append(L".xx.");
	Tetromino[3].append(L"....");

	Tetromino[4].append(L"..x.");
	Tetromino[4].append(L".xx.");
	Tetromino[4].append(L"..x.");
	Tetromino[4].append(L"....");
			  
	Tetromino[5].append(L"....");
	Tetromino[5].append(L".xx.");
	Tetromino[5].append(L".x..");
	Tetromino[5].append(L".x..");

	Tetromino[6].append(L"....");
	Tetromino[6].append(L".xx.");
	Tetromino[6].append(L"..x.");
	Tetromino[6].append(L"..x.");

	playingField = new unsigned char[fieldWidth * fieldHeight];

	for (int x = 0; x < fieldWidth; x++)
		for (int y = 0; y < fieldHeight; y++)
			playingField[y*fieldWidth + x] = (x == 0 || x == fieldWidth-1 || y == fieldHeight-1) ? 9 : 0;


	HANDLE hConsole = CreateConsoleScreenBuffer(GENERIC_READ | GENERIC_WRITE, 0, NULL, CONSOLE_TEXTMODE_BUFFER, NULL);
	SetConsoleActiveScreenBuffer(hConsole);
	DWORD dwBytesWritten = 0;

	wchar_t *screen = new wchar_t[screenWidth * screenHeight];

	for (int i = 0; i < screenWidth*screenHeight; i++)
			screen[i] = L' ';


	bool bGameOverFlag = false;
	int nCurrentPiece = 0;  // values allowed 0-7
	int nCurrentX = fieldWidth / 2;
	int nCurrentY = 0;
	int nCurrentRotation = 0;
	bool bRotateHold = false;
	int nSpeed = 20;
	int nCounter = 0;
	bool bForceDown = false;
	int nPieceCount = 0;
	vector<int> vLines;
	int nScore = 0;
	while (!bGameOverFlag)
	{
		this_thread::sleep_for(50ms);
		nCounter++;
		bForceDown = (nSpeed == nCounter);
		//				right    left  down   z
		int keys[4] = { '\x27','\x25','\x28','Z' };
		bool bKeys[4];
		for (int i = 0; i < 4; i++)
		{
			SHORT state = GetAsyncKeyState(keys[i]);
			bool isDown = (0x8000 & state) != 0;
			bKeys[i] = isDown;
		}



		if(bKeys[0] && DoesPieceFit(nCurrentPiece,nCurrentX+1,nCurrentY,nCurrentRotation))
			nCurrentX+=1;

		if (bKeys[1] && DoesPieceFit(nCurrentPiece, nCurrentX-1, nCurrentY, nCurrentRotation))
			nCurrentX-=1;

		if (bKeys[2] && DoesPieceFit(nCurrentPiece, nCurrentX, nCurrentY+1, nCurrentRotation))
			nCurrentY+=1;

		if (bKeys[3])
		{
			if (!bRotateHold && DoesPieceFit(nCurrentPiece, nCurrentX, nCurrentY, nCurrentRotation + 1))
			{
				nCurrentRotation += 1;
				bRotateHold = true;
			}
		}
			
		else
		{
			bRotateHold = false;
		}


		if (bForceDown)
		{
			nPieceCount++;

			// update difficulty after 20 piece
			if (nPieceCount % 20 == 0)
				if (nSpeed >= 10)
					nSpeed--;

			nCounter = 0;
			if (DoesPieceFit(nCurrentPiece, nCurrentX, nCurrentY+1, nCurrentRotation))
			{
				nCurrentY++;
			}
			else        // piece can't move downwards anymore
			{
				// lock the piece in place by drawing it to the playing field
				for(int px = 0; px < 4; px++)
					for (int py = 0; py < 4; py++)
						if (Tetromino[nCurrentPiece][Rotate(px, py, nCurrentRotation)] == L'x')
							playingField[(nCurrentY + py) * fieldWidth + (nCurrentX + px)] = nCurrentPiece + 1;
				

				// Look for lines and set them to '=' sign and add it to the vector
				for (int py = 0; py < 4; py++)
				{
					if (nCurrentY + py < fieldHeight - 1)
					{
						bool bLine = true;
						for (int px = 1; px < fieldWidth - 1; px++)
						{
							bLine &= playingField[(nCurrentY + py) * fieldWidth + px] != 0;

						}
						if (bLine)
						{
							for (int px = 1; px < fieldWidth - 1; px++)
								playingField[(nCurrentY + py) * fieldWidth + px] = 8;
							vLines.push_back(nCurrentY+py);
						}
					}
				}

				nScore += 25;
				if (!vLines.empty())
					nScore += (1 << vLines.size()) * 100;

				// spawn the next piece
				nCurrentX = fieldWidth / 2;
				nCurrentY = 0;
				nCurrentRotation = 0;
				nCurrentPiece = rand() % 7;


				//Game Over Condition
				bGameOverFlag = !DoesPieceFit(nCurrentPiece, nCurrentX, nCurrentY, nCurrentRotation);
			}
			
		}



		// Drawing the border of the playing field
		for (int x = 0; x < fieldWidth; x++)
			for (int y = 0; y < fieldHeight; y++)
				screen[(y + 2) * screenWidth + (x + 2)] = L" ABCDEFG=#"[playingField[y * fieldWidth + x]];

		// Drawing the piece
		for (int x = 0; x < 4; x++)
			for (int y = 0; y < 4; y++)
				if (Tetromino[nCurrentPiece][Rotate(x, y, nCurrentRotation)] == L'x')
					screen[(nCurrentY + y + 2) * screenWidth + (nCurrentX + x + 2)] = nCurrentPiece+65;

		swprintf(&screen[2 * screenWidth + fieldWidth + 6], 16, L"SCORE: %8d", nScore);
		// push the pieces down and remove lines
		if (!vLines.empty())
		{
			WriteConsoleOutputCharacter(hConsole, screen, (screenWidth * screenHeight), { 0,0 }, &dwBytesWritten);
			this_thread::sleep_for(400ms);

			for (auto& height : vLines)
				for (int px = 1; px < fieldWidth - 1; px++)
				{
					for (int py = height; py > 0; py--)
						playingField[py * fieldWidth + px] = playingField[(py - 1) * fieldWidth + px];

					playingField[px] = 0;
				}
			vLines.clear();
		}

		WriteConsoleOutputCharacter(hConsole, screen, (screenWidth * screenHeight), { 0,0 }, &dwBytesWritten);
		
	}
	CloseHandle(hConsole);
	cout << "Game Over!! Score : " << nScore << endl;
	system("pause");
	return 0;
}
