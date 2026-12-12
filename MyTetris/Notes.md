2026-11-02 05:44

Tags: [[C++]] [[Projects]] 
# One Lone Coder -Tetris
### Why is he using wstring instead of regular string?
To support unicode. 
Assets are created using array of strings with a size of 7

### Why is he using the one dimensional array instead of the two dimensional array?
The reason why he does this is because otherwise he has to  create a different asset for each rotated piece. If he just uses a one dimensional array he will be able to use mathematical formulas to rotate each asset instead of creating new ones.

### Mathematical Formulas for rotation
![[Pasted image 20261102074730.png|167]]Here in this picture you can see the 2 dimensional array of x rows and y columns.
To find an index "i" in this array you have to use the formula 
***i = yw +x    (first element + yw +x)***
if you look at the Y axis you can see that it increases 4 times as we progress through it so '**+4y**'
similarly look at the X axis it increases by one so '**+x**'

Let's look at it after rotating 90 degrees now 
![[Pasted image 20261104111520.png|182]]if you look at X axis it decreases by 4 so '**(-4x)**' and the Y axis also decreases by 1 so '**1y**'
***Formula = 12 + y - (4x)**
**General formula = w(w-1) -y-wx***

Similarly we can rotate and derive the formulas for 180 and 270
***For 180*** 
***i = 15 -4y -x**  
**General formula  i =(w^2 -1) - wy -x***
***For 270***
***i = 3-y +4x***
***General Formula i = (w-1) - y + wx**

## Rotate Function
The Rotate Function returns the appropriate index equation based on the rotation given
The function takes parameters x, y, and r which represent position x, position y and rotation respectively.

### What is the difference between unsigned char and a regular char?
He says he is using it because he wants to represent 0 as empty space, 1 to represent a shape and 2 represent a different shape and so on.
**You can try and use regular char and see what is wrong in using that**

### Playing Field
To create a playing field we dynamically create an array of size (field width \* field height.)
Then we loop through it and sets all the values to 0 except the borders which will be set to 9.

### Creating a screen 
Now that we have all the assets for the game we need a screen to draw them.
We have to create a screen because every time we write to the console it writes below what was already there which is not the desired outcome that we want.
To make the screen, we use the windows API  to create a console. 
Like we did with the playing field we have to make  **wchar_t** array of length (screen width \* screen height) which is dynamically created.
Then we loop through it and set all of them to empty string ( L' ' )

```
wchar_t *screen = new wchar_t[screenWidth*screenHeight];
for (int i = 0; i < screenWidth*screenHeight; i++)
			screen[i] = L' ';
```

We use the CreateConsoleScreenBuffer function to create a handle to the buffer.

```
HANDLE hConsole = CreateConsoleScreenBuffer(GENERIC_READ | GENERIC_WRITE, 0, NULL, CONSOLE_TEXTMODE_BUFFER, NULL);
\\ parameter 1: access rights we have to the buffer
   parameter 2: whether we want to share the buffer. 0 means no sharing
   parameter 3: security attributes, Null gives it the default security attributes
   parameter 4:CONSOLE_TEXTMODE_BUFFER what kind of buffer do you want. This is the only                 supported one actually
   parameter 5: should be NULL (this is what Microslop says in docs)
```

The handle here is, kind of an ID. I actually thought it was a pointer. But it is an ID that the OS gives to the buffer which we can use to reference it when we want to do something with it.

```
SetConsoleActiveScreenBuffer(hConsole);
```
Now using the  **SetConsoleActiveScreenBuffer** function we tell the console to use that buffer.
### **Analogy that I come up with**
Think of the buffer as an empty sheet of paper. 
The **CreateConsoleScreenBuffer** is equivalent to us taking an empty sheet of paper from a drawer and giving it an ID to identify that sheet. 
Now during an exam we put it on writing board and then write on it.
The **SetConsoleActiveScreenBuffer** is basically doing that it is the action of taking that paper and putting it on the writing board.

### Writing to the buffer
To write to the buffer we just created, we can use 
```
WriteConsoleOutputCharacter(hConsole, screen, screenWidth * screenHeight, { 0,0 }, &dwBytesWritten);
// parameter 1: This should be handle to the screen buffer
   parameter 2: The characters that should be written to the buffer
   parameter 3: The length of the characters to be written
   parameter 4: Specifies the first cell in the console screen buffer to which characters                 should be written every time. {0,0} is the upper left corner where we                     start writing.
   parameter 5: it tracks the number of characters written( useless for us)
```

### Game Loop
The game loop is where the magic happens. All the logic for the game is written inside this loop.
The while loop is run using a flag condition which determines if the game is over or not.
```
bGameOver= False
while(!bGameOver){
//code

WriteConsoleOutputCharacter(hConsole, screen, screenWidth * screenHeight, { 0,0 }, &dwBytesWritten);
}
```
We'll place our **WriteConsoleOutputCharacter** inside this loop to write to the screen every time we draw something extra to the screen.
### Drawing the field
Now to draw the playing field to the screen. 
We are writing 2 positions away from the left and top since we don't want it be close to the border of the console.
We loop through the screen array using the field width and field height. We check the same indexes in the playing field and set all the positions that is marked as **0** to empty space and places marked as  ' **9** ' to ' **#** ' symbol. 

```
// This will draw the static assets like the wall and already placed tetrominos
for(int i =0; i<fieldwidth; i++)
{
	for(int j=0; j<fieldheight;j++)
	{
	screen[(y+2)*screenwidth+(x+2)] = L" ABCDEFG=#"[playingField[y*fieldwidth+x]]
	}
}
```

### Checking if the piece fits a position (Collision Detection)
![[Pasted image 20261110192752.png|163]]
To check if the tetromino asset is hitting any other asset or the wall what we do is essentially we loop through that tetromino array which is a 4 x 4 array. 
Then check if a position has an **L'x'** value and a non zero value at the same time, if it does then that means there is another piece or a wall there and our current piece does not fit. 
Look at the picture you can see '**x**' and  '**4**' collides which means it does not fit.
The functions parameters are 
![[Pasted image 20261110205631.png|202]]
tetromino piece, 
rotation of the current piece (The index formula it is using)
position x -> the x position of the first cell of the tetromino asset  (look at picture)
position y -> the y position of the first cell of the tetromino asset (look at picture)
```
bool DoesPiceFit(int ntetromino, nRotation, posX, posY)
{
	for(int x=0 ; x<4 ; x++)
	{
		for(int y=0; y<4; y++)
		{
			// getting the index formula of the piece
			int pi = Rotate(x,y, nRotation);
			
			// calculating the position of the currrent cell in playing field
			int fi = (posY+y)*fieldwidth + (posX+x)
			
			//Checking the position if it is inside the playing field
			if( (posX + x) > 0 && (posX + x ) < fieldwidth)
			{
				if( (posY + y) > 0 && (posY + y ) < fieldheight)
				{
					if(tetromino[ntetromino][pi] == L'x' && playingfield[fi] != 0)
						return false;
				}
			}
		}
	}
	return true;
}

```

### Things to keep track of in Tetris (Game State)
Tetris is a simple game so we only need to track the **position**, **rotation** and **what piece** is currently falling
```
nCurrentPiece = 0;
nCurrentRotation = 0;
nCurrentX = fieldWidth/2; // middle of pField
nCurrentY = 0             // top of pField
```

### Drawing the piece 
We iterate through the tetromino piece and check if it is **L'x'** . Then we map it to the screen array.
After that when we call the **WriteConsoleOutputCharacter** function it draws the screen, which already has the piece mapped in it.
```

// The reason for +65 is because we are setting current
piece as 0 - 7. so 0+65 = 65 and 65 in ASCII is A and 66 in ASCII is B and so on..
  
for (int x = 0; x<4; x++)
{
	for(int y = 0; y<4; Y++)
	{
		if(tetromino[nCurrentPiece][Rotate(x,y,nCurrentRotation)] == L'x' )
			screen[(nCurrentY + y + 2)* screenwidth + (nCurrentX +x+2) ] = nCurrentPiece + 65;
	}
}
```

### Run and check everything if it's working
### Game Timing
In Tetris we move cell by cell so we can use integers for movement. Here in this game we use a delay of 50ms so  the while loop runs  every time after stopping for 50ms.

```
this_thread::sleep_for(50ms)
```

### Game Inputs
Since it is Tetris all we need is 4 keys. **Down** , **Left** and **Right** arrow keys and **Z** for rotating the piece.
For reading the inputs from the keyboard we can use a function provided by the windows API. **GetAsyncKeyState (' key')**  which will tell us whether a key is pressed or not.  
We have to be little clever here because that function will only take one parameter so we have to call it 4 times. When we have to repeat something again and again what we do in programming. Ahh yes Loops, we'll first create an array of 4 keys and loop through them and call the **GetAsyncKeyState ()** function on them. 
The **GetAsyncKeyState ()** function returns a 16 bit binary value in which the top 15 bit will be 1 if the key is being pressed otherwise it'll be 0.
```
bit:   15  14  13  12  11  10   9   8   7   6   5   4   3   2   1   0
       [D]  .   .   .   .   .   .   .   .   .   .   .   .   .   .  [P]
        ^                                                           ^
        |                                                           |
   "key is DOWN right now"                          "was pressed since last check"
                                                      (not reliable, ignore it)
```

Then we do bitwise **&** operation on that 16 bit value with 0x8000 to get either 0 or 1. It is kind of a mask to remove the first bit at position 0.

Key Pressed
```
  return value:  1000 0000 0000 0001
& 0x8000:        1000 0000 0000 0000
  ------------------------------------
  result:        1000 0000 0000 0000   = 0x8000  → not zero → true
```

Key not pressed
```
  return value:  0000 0000 0000 0001
& 0x8000:        1000 0000 0000 0000
  ------------------------------------
  result:        0000 0000 0000 0000   = 0       → zero → false
```

This is the entire code
```   
               right  left   down  z key
int keys[4] = { \x27, \x25, \x28, 'Z' };
bool bKey[4];
for(int k = 0; k < 4: k++ )
{
	SHORT state = GetAsyncKeyState(keys[k]);
	bool isDown = (0x8000 & state) != 0
	bKey[k] = isDown;
	
}
```
So here we can see after we filter out using the & operation we get 0 or 1,  which we check against the not equal to zero condition to convert it to a Boolean and assigns that value to another Boolean array.
We know which key is pressed, now we should assign some action to it.
The Z key is for rotation and the others are for moving the piece.

```
// if right key pressed, is it okay to move it right?
if (bKey[0] && DoesPieceFit(nCurrentPiece, nCurrentRotation, nCurrentX + 1, nCurrentY )
{
	nCurrentX++;
}

// if left key pressed, is it okay to move it left?
if (bKey[1] && DoesPieceFit(nCurrentPiece, nCurrentRotation, nCurrentX - 1, nCurrentY )
{
	nCurrentX--;
}

// if down key pressed, is it okay to move it down?
if (bKey[2] && DoesPieceFit(nCurrentPiece, nCurrentRotation, nCurrentX, nCurrentY+1 )
{
	nCurrentY++;
}
```

For rotation we need to add something extra because we don't want it to keep on rotating while  we hold the Z key. We want only one rotation per key press so that's what we're gonna do. To implement this we will just use a flag.

```
bool RotateHold = false; \\\outside while loop

if (bKey[3])
{
	if(!RotateHold && DoesPieceFit(nCurrentPiece, nCurrentRotation + 1, nCurrentX, nCurrentY ))
	{
		nCurrentRotation++;
		RotateHold = true;
	}
}
else 
{
	RotateHold = false;
}
		

```

### Forcing the piece Down
This is the core mechanic of the game, idk if that's what you call it anyways, we have to make the piece go down by it's own. so what we'll do is set up a logic where we'll create a counter which force the piece to go down after every 20 iterations of the while loop. For this we need a counter
to count the number of times the while has ran.

```
int nSpeed = 20;
int nSpeedCounter = 0;
bool bForceDown = false;
while(!bGameOver)
{
	nSpeedCounter++;
	bForceDown = (nSpeedCounter == nSpeed);
	
	// if it is true that means 20 while loop iterations has been done or 1s has passed
	if (bForceDown)
	{
		if(DoesPieceFit(nCurrentPiece, nCurrentRotation, nCurrentX, nCurrentY+1 ))
			nCurrentY++;
		else
		{
		//code
		}
	}
	nSpeedCounter = 0;
}
```

We reset the counter again after we force it down by one unit and wait for 1s to pass or 20 iterations to complete.

If the piece can't move downwards anymore then that means we have reached the bottom. If that's the case we need to do a series of things.
- Step 1 : Lock the piece in place
- Step 2 : Check if we got any lines
- Step 3: Choose the next piece
- Step 4: Game over condition

### Locking the current piece in place
In this step what we are doing is moving the current piece to the background. Just like how we are drawing the borders using the playingField array we will add this piece permanently to the playing field, this will draw it just like the wall making it essentially a part of the wall. (hope that makes sense to you)

```
// nCurrentX and nCurrentY are the positions of the first cell of the tetromino asset in the playing field

for (int px=0; px<4; px++)
{
	for(int py=0; py <4; py++)
	{
		// here we add 1 to currentpiece because remember the " ABCDEFG=#". In
		this the first position is empty space which is 0. One of our piece is 0 
		so we have to add one to it otherwise that piece will be drawn as empty
		space instead of 'A'.
		
		if(tetromino[nCurrentPiece][Rotate(px,py,nCurrentRotation)] == L'x')
			pField[(nCurrentY+py) * fieldwidth + (nCurrentX + px)] = nCurrentPiece+1;
	}
}
```
### Game Over Condition
we can do this simply by calling the **DoesPieceFit ()** function and assigning it to the **bGameOver** flag
```
bGameOver = !DoesPieceFit(nCurrentPiece, nCurrentRotation,nCurrentX,nCurrentY);
```

### Choosing the next piece
Choosing the next piece is also simple we can just reset the current positions and rotations of the piece and to get another piece we call the rand function and get a value between 0-7

```
nCurrentX = fieldWidth/2 (setting the piece to centre)
nCurrentY = 0; (top position)
nCurrentRotation = 0;
nCurrentPiece = rand() % 7; (choose a piece at random)
```

#### **Now test everything whether it is working or not**

### Check for lines
Instead of going through the entire playing field array we can check from the position where the current piece or last piece was placed. This is a neat optmization trick which will help us to do less work because the only place lines can occur is the place where the last piece was placed. so we'll go only through the height of that asset and check the entire width of the playing field

we will start from the first cell of the tetromino asset so that is the height from which we'll start our check. Since we have to check the entire width of the playing field by keeping the height constant we'll set the first loop as to be y **( look at the code if you don't understand this )**.

The second loop inside the first loop is to check each position along the x axis. If the entire row has L'x' values in it we say that it is a line and replace it with **"="**  sign  

If there is a line we'll store that "y value " or the row to a **vector**

## Observations and doubts when I was writing the code
The reason why in the second loop we are not using (nCurrentX+x) in the pFieldarray index is because we have to check the entire width of the playing field not just the from the last asset begins. (nCurrentX is the first cell of the current asset)

```
(pField[(nCurrentY+py) * nFieldWidth + px])
pField[(nCurrentY+py) * nFieldWidth + px]
```


```
vector<int> vLines;

// first loop from the tetromino height
for (int py=0; py<4; py++)
{
	if (nCurrentY+py <fieldHeight-1)
	{
		//second loop to check the row
		bool bLine = true;
		for (int px = 1; px < fieldWidthe-1;px++ )
		{
			bLine&= (pField[(nCurrentY+py) * nFieldWidth + px]) != 0 ;
		}
		
		if (bLine)
		{
			// if it is a line set that to '=' sign
			for (int px = 1; px < fieldheight-1;px++ )
				pField[(nCurrentY+py) * nFieldWidth + px] = 8;
			vLines.push_back(nCurrentY+py)
		}
	}
}
```

### Move pieces down 

Now we draw the line in between the frames and add a delay to it afterwards so that we can see the '=' for half a second before it disappears. If we don't add this delay it'll disappear instantly and we won't see that satisfying effect of blocks coming down

The pField \[px] is basically the 0th row. At 0th row the formula becomes like this 
```
// py = 0
pField[0 * nFieldWidth + px]

// which is qual to 
pField[px]

```

![[Pasted image 20261203081223.png]]

```
if(!vLines.empty())
{
	for ( auto &v : vLines)
	{
		for(int px = 1; px < nfieldWidth - 1; px++)
		{
			// this loop goes from the line to the top of the playing field except
			the 0th row so that is why we set it to 0 explicitly
			
			for (int py = v ; py > 0; py--) 
			{
				pField[py*nFieldWidth + px] = pField[(py-1)*nFieldWidth + px];
			}
			pField[px]=0;
		}
	}
	vLines.clear();
}
```

Here it is moved down column wise not an entire row is moved down at once. The fist column is moved down then the second and so on. The first loop controls the column change (horizontal) and second loop controls row change (vertical)

### Difficulty 

To increase the difficulty of the game what we do is increase the speed at which the piece falls down. For this we need to keep track of the number of pieces we are spawning each time.
We'll increase the speed of the game after every 10 pieces.

For this we reduce the nSpeed (count of number of times the while loop runs so when this gets smaller game gets faster) variable everytime the new variable nPieceCount becomes a multiple of 10


```
nPieceCount++
if(nPieceCount % 10 == 0)
	if(nSpeed >= 10) nSpeed--
```

### Scoring

Every time the player puts a piece down we give them 25 points. We also want to encourage the players to take risks and reward them for it.  If the player gets a single line we'll give them 100 points and if they get 4 lines at one go we'll give them 1600 points

```
if(!vLines.empty())
	nScore+= (1 << vLines.size()) * 100; 
```

#### Left Shift operation
```
                         1  (<< 2)  
Left shift operation is  1   * 2ⁿ

1 << n is a left shift operation, it moves all the bits of number in
binary to the left by n digits and fill the right with zeroes

1 << 0 0000 0001 = 1
1 << 1 0000 0010 = 2
1 << 2 0000 0100 = 4

```


#### Right Shift operation
```
                         1  (÷ 2ⁿ)
Right shift operation is 1  >> n 

```1 >> n is a right shift operation, it moves all the bits of number in
binary to the right by n digits and fill the left most bits with zeroes

16 in binary is 0001 0000
16 >> 1   0000 1000  = 8   which is 16/2 

```


Finally we'll display the scoring using **swprintf_s ()** function from windows

```
swprintf_s(&screen[2*nscreenwidth + nFieldwidth + 6] , 16 , L"SCORE: %8d", nScore)
// parameter 1 : buffer or storage location to write output
// parameter 2 : size of the buffer
// parameter 3 : format control string
```

### After hitting the Game Over

We'll close the handle to the buffer using **CloseHandle()** function from windows API
```
CloseHandle(hHandle)
cout<< "Game Over!! Score : "<< nScore<<endl;
system("pause")
```

# References
Video tutorial: https://www.youtube.com/watch?v=8OK8_tHeCIA
Git hub repo: https://github.com/OneLoneCoder/Javidx9/blob/master/SimplyCode/OneLoneCoder_Tetris.cpp

