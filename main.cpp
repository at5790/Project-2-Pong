#include "CS3113/Entity.h"
#include <random>
#include <ctime>
#include <cstdlib>
/**
* Author: [Atiya THounaojam ]
* Assignment: Pong Clone
* Date due: [june 6, 2026]
* I pledge that I have completed this assignment without
* collaborating with anyone else, in conformance with the
* NYU School of Engineering Policies and Procedures on
* Academic Misconduct.
**/
// Global Constants
constexpr int SCREEN_WIDTH  = 1200,
              SCREEN_HEIGHT = 800,
              FPS           = 120;

constexpr char    BG_COLOUR[] = "#C0897E";
constexpr Vector2 ORIGIN      = { SCREEN_WIDTH / 2, SCREEN_HEIGHT / 2 },
            PONG_INIT_POS  = { ORIGIN.x, ORIGIN.y};


constexpr int   NUMBER_OF_TILES         = 20,
                NUMBER_OF_BLOCKS        = 3,

                MAX_NUM_PONGS         = 9;


constexpr float //TILE_DIMENSION          = 50.0f,
                
                PONG_DIMENSION          = 50.0f,
                BEE_DIMENSION           = 150.0f,
                BEE_SPEED = 250.0f,

                // in m/ms², since delta time is in ms
                //ACCELERATION_OF_GRAVITY = 981.0f,
                FIXED_TIMESTEP          = 1.0f / 60.0f;
                //END_GAME_THRESHOLD      = 800.0f; moved to variable 

constexpr float PONG_SPEED = 50.0f;


constexpr Vector2 BEE_SCALE = { BEE_DIMENSION, BEE_DIMENSION};

Vector2 gPlayerMovement = { 0.0f, 0.0f },
        gFakeBeeMovement = { 0.0f, 0.0f };


constexpr char FLOWER[] = "assets/game/u7pt4l5t4apcb648e77usqks3o.png";
constexpr char BEE[] = "assets/game/bee-png-45393.png";
constexpr char FAKEBEE[] = "assets/game/clipart1165614.png";
constexpr char DAY[] = "assets/game/istockphoto-184857129-612x612.jpg";
constexpr char WIN[] = "assets/game/pngegg.png";

// Global Variables
AppStatus gAppStatus   = RUNNING;
float gPreviousTicks   = 0.0f,
      gTimeAccumulator = 0.0f;

Vector2 gPongsMovements [MAX_NUM_PONGS] ; // to keep track of the movements of all the pongs
int      gCurrPongs        = 0;

PlayerCount Players = ONE;
bool gFakeBeeMovingUp = true;

int playerScore = 0;
int fakeBeeScore = 0;
int END_GAME_THRESHOLD      = 0; 
int winner = 0;

// Entity *gXochitl = nullptr;
// Entity *gTiles   = nullptr;
// Entity *gBlocks  = nullptr;

Entity *gPong = nullptr; 
Entity *gPlayer = nullptr;
Entity *gFakeBee = nullptr;

Texture2D gFlowerTexture;
Texture2D gBeeTexture; 
Texture2D gFakeBeeTexture; 
Texture2D gWinnerTexture;
Texture2D gDayTexture;

// Function Declarations
void initialise();
void processInput();
void update();
void render();
void shutdown();

void spawnPong(Entity& pong, int index);
void gameStart(int pong);

// spawns pong and sets randomized diagonal movements, looked up how to do the randomized numbers because I forgot C++ but the random direction and negation was my idea
void spawnPong(Entity& pong, int i) {

    int yRand = rand() % 2; 
    int xRand = rand() % 2; 

    pong.setPosition(PONG_INIT_POS);

    if (yRand == 0) {
        gPongsMovements[i].y = PONG_SPEED;
    } else {
        gPongsMovements[i].y = -PONG_SPEED;
    } 

    if (xRand == 0) {
        gPongsMovements[i].x = PONG_SPEED;
    } else {
        gPongsMovements[i].x = -PONG_SPEED;
    }

}

// game starts with pressed amount of pongs
void gameStart(int amnt) {
    gCurrPongs = amnt;

    for ( int i = 0 ; i < gCurrPongs; i++ ) {
        spawnPong(gPong[i],i);
    };

};

void initialise()
{   
    // for random searched up rand and how it works because forgot 
    srand(time(nullptr));

    InitWindow(SCREEN_WIDTH, SCREEN_HEIGHT, "Physics");

    gFlowerTexture = LoadTexture(FLOWER);
    gBeeTexture = LoadTexture(BEE);
    gFakeBeeTexture = LoadTexture(FAKEBEE);
    gDayTexture = LoadTexture(DAY);
    gWinnerTexture = LoadTexture(WIN);

    /*
        ----------- PROTAGONIST -----------
    */
//     Entity(Vector2 position, Vector2 scale, const char *textureFilepath, 
//         EntityType entityType);

    gPlayer = new Entity (
        {100.0f, SCREEN_HEIGHT / 2.0f}, // position
        {BEE_DIMENSION, BEE_DIMENSION},  // scale
        "assets/game/bee-png-45393.png",        // texture file address
        PLAYER                         // entity type
    );

    gPlayer->setSpeed(BEE_SPEED);

    // gXochitl->setColliderDimensions({
    //     gXochitl->getScale().x / 3.0f,
    //     gXochitl->getScale().y / 3.0f
    // });

    gPlayer->setColliderDimensions({
        gPlayer->getScale().x ,
        gPlayer->getScale().y
    });

    // Antogonist 

    gFakeBee = new Entity (
        {SCREEN_WIDTH - BEE_DIMENSION + 70.0f, SCREEN_HEIGHT / 2.0f}, // position 
        {BEE_DIMENSION, BEE_DIMENSION},  // scale
        "assets/game/clipart1165614.png",        // texture file address
        PLAYER                         // entity type
    );  
    gFakeBee->setSpeed(BEE_SPEED);

    // gXochitl->setColliderDimensions({
    //     gXochitl->getScale().x / 3.0f,
    //     gXochitl->getScale().y / 3.0f
    // });

    gFakeBee->setColliderDimensions({
        gFakeBee->getScale().x ,
        gFakeBee->getScale().y
    });


        // /*
    //     ----------- BLOCKS -----------
    // */
    // gBlocks = new Entity[NUMBER_OF_BLOCKS];

    // for (int i = 0; i < NUMBER_OF_BLOCKS; i++) 
    // {
    //     // assets from @see https://kenney.nl/assets/pixel-platformer-industrial-expansion
    //     gBlocks[i].setTexture("assets/game/tile_0061.png");
    //     gBlocks[i].setEntityType(BLOCK);
    //     gBlocks[i].setScale({TILE_DIMENSION, TILE_DIMENSION});
    //     gBlocks[i].setColliderDimensions({TILE_DIMENSION, TILE_DIMENSION});
    // }

    // gBlocks[0].setPosition({ORIGIN.x - TILE_DIMENSION * 3, ORIGIN.y - TILE_DIMENSION * 2.5f});
    // gBlocks[1].setPosition({ORIGIN.x, ORIGIN.y - TILE_DIMENSION * 2.5f});
    // gBlocks[2].setPosition({ORIGIN.x + TILE_DIMENSION * 3, ORIGIN.y - TILE_DIMENSION * 2.5f});

    // PONG 
    gPong = new Entity[MAX_NUM_PONGS];

        for (int i = 0; i < MAX_NUM_PONGS; i++) 
    {
        gPong[i].setTexture("assets/game/toppng.com-sun-transparent-background-451x476.png");
        gPong[i].setEntityType(PONG);
        gPong[i].setScale({PONG_DIMENSION, PONG_DIMENSION});
        gPong[i].setColliderDimensions({PONG_DIMENSION, PONG_DIMENSION});
    }

    gameStart(1);

    SetTargetFPS(FPS);
}

void processInput() 
{   
    if (IsKeyPressed(KEY_T)) {
        switch (Players)
        {
            case  ONE: Players = TWO;  break;
            case  TWO: Players = ONE; break;
            default:             break;
        };
    }
    

    if (IsKeyPressed(KEY_TWO)) {
        gameStart(10);
        END_GAME_THRESHOLD = 6;
    }
    else if (IsKeyPressed(KEY_THREE)) {
        gameStart(7);
        END_GAME_THRESHOLD = 4;

    } else if  (IsKeyPressed(KEY_ONE)) {
        gameStart(1);
        END_GAME_THRESHOLD = 1;
    }
    

    // gXochitl->resetMovement();
    gPlayer->resetMovement();
    gFakeBee->resetMovement();

    Vector2 gPlayerPosition = gPlayer->getPosition();
    Vector2 gFakeBeePosition = gFakeBee->getPosition();

    if (Players == TWO) {
        if      (IsKeyDown(KEY_W) && (gPlayerPosition.y > 0.0f)) gPlayer->moveUp();
        else if (IsKeyDown(KEY_S) && (gPlayerPosition.y < SCREEN_HEIGHT)) gPlayer->moveDown();

        if      (IsKeyDown(KEY_UP) && (gFakeBeePosition.y > 0.0f)) gFakeBee->moveUp();
        else if (IsKeyDown(KEY_DOWN) && (gFakeBeePosition.y < SCREEN_HEIGHT)) gFakeBee->moveDown();

    } else if (Players == ONE) {
        if      (IsKeyDown(KEY_W) && (gPlayerPosition.y > 0.0f)) gPlayer->moveUp();
        else if (IsKeyDown(KEY_S) && (gPlayerPosition.y < SCREEN_HEIGHT)) gPlayer->moveDown();

        if (gFakeBeePosition.y <= 0.0f) {
            gFakeBeeMovingUp = false;
        } else if (gFakeBeePosition.y >= SCREEN_HEIGHT - gFakeBee->getScale().y) {
            gFakeBeeMovingUp = true;
        }

        if (gFakeBeeMovingUp) {
            gFakeBee->moveUp();
        } else if (!gFakeBeeMovingUp){
            gFakeBee->moveDown();
        }

    }

    // to avoid faster diagonal speed
    // if (GetLength(gXochitl->getMovement()) > 1.0f) 
    //     gPlayer->normaliseMovement();

    if (IsKeyPressed(KEY_Q) || WindowShouldClose()) gAppStatus = TERMINATED;
}

void update() 
{
    // Delta time
    float ticks = (float) GetTime();
    float deltaTime = ticks - gPreviousTicks;
    gPreviousTicks  = ticks;

    // Fixed timestep
    deltaTime += gTimeAccumulator;

    if (deltaTime < FIXED_TIMESTEP)
    {
        gTimeAccumulator = deltaTime;
        return;
    }

    while (deltaTime >= FIXED_TIMESTEP)
    {
        // gXochitl->update(FIXED_TIMESTEP, gTiles, NUMBER_OF_TILES);
        gPlayer->update(FIXED_TIMESTEP, nullptr, 0);
        gFakeBee->update(FIXED_TIMESTEP, nullptr, 0);

        // "HINT: Generate every object that could be on the screen at any given time, but any object that isn't currently being used should not be rendered nor updated."
        
        // Only currBalls have positions being updated and checked
        for (int i = 0; i < gCurrPongs; i++) { // i is the exact pong 
         
            // mPosition.y += mVelocity.y * deltaTime;
            // checkCollisionY(collidableEntities, collisionCheckCount); 

            // mPosition.x += mVelocity.x * deltaTime;
            // checkCollisionX(collidableEntities, collisionCheckCount);

            Vector2 mPosition = gPong[i].getPosition(); //to get the position of each pong i
            
            mPosition.y += gPongsMovements[i].y * deltaTime; //pong i movements 
            mPosition.x += gPongsMovements[i].x * deltaTime;

        
            // used Chat to figure out why Pong was sticking and how to solve it originally just had this 
            //
            // if (gPong[i].checkCollision(gPlayer) || gPong[i].checkCollision(gFakeBee)) { // bee goes beyond barrier so keeps saying true for checkCollision 
            //     gPongsMovements[i].x *=-1.0f; // goes other direction if so
            // }

            // checkCollision added in header to check if pong touched the paddle "bee or fake bee" 
            if (gPong[i].checkCollision(gPlayer)) {

                mPosition.x = gPlayer->getPosition().x + gPlayer->getScale().x; // moving the m position to the right by addition
                gPongsMovements[i].x *=-1.0f; // goes other direction
                gPong[i].setPosition(mPosition); //updates position of pong i


            } else if (gPong[i].checkCollision(gFakeBee)) { 
                mPosition.x = gFakeBee->getPosition().x - gFakeBee->getScale().x; // moving the m position to the left by subtraction
                gPongsMovements[i].x *=-1.0f; // goes other direction
                gPong[i].setPosition(mPosition); //updates position of pong i
            }
            
            // gBlocks[0].setPosition({ORIGIN.x - TILE_DIMENSION * 3, ORIGIN.y - TILE_DIMENSION * 2.5f});

            gPong[i].setPosition(mPosition); //updates position of pong i
            
            //Y checks 
            if (mPosition.y < 0.0f) { // 0.0 is top
                gPongsMovements[i].y *= -1.0f;
            }

            if (mPosition.y > SCREEN_HEIGHT - gPong[0].getScale().y) { // Screen height - pong height is bottom 
                gPongsMovements[i].y *= -1.0f;
            }

            gPong[i].setPosition(mPosition); 

            //X Checks

            if (mPosition.x < 0.0f) {
                fakeBeeScore++;
                gPong[i].deactivate();
            }
            if (mPosition.x > SCREEN_WIDTH){
                playerScore++;
                gPong[i].deactivate();

            }
            gPong[i].setPosition(mPosition); //updates position of pong i
        }

        deltaTime -= FIXED_TIMESTEP;
    }

    // if (gXochitl->getPosition().y > END_GAME_THRESHOLD) // checks if she falls off the map and quits 
    //     gAppStatus = TERMINATED;

    if (playerScore > END_GAME_THRESHOLD) {
        winner = 1; // player 1 wins 

    } else if (fakeBeeScore > END_GAME_THRESHOLD) {
        winner = 2; // player 2 wins
    }


}

void render()
{
    BeginDrawing();
    ClearBackground(ColorFromHex(BG_COLOUR));

    //used Chat to hard code position because I copied taken from project 1 and all variables were gone
    // Winer
    // Whole texture (UV coordinates)
    Rectangle textureArea4 = {
        // top-left corner
        0.0f, 0.0f,

        // bottom-right corner (of texture)
        static_cast<float>(gWinnerTexture.width),
        static_cast<float>(gWinnerTexture.height)
    };

    // Destination rectangle – centred on gPosition
    Rectangle destinationArea4 = {
        SCREEN_WIDTH / 2 - 150.0f,
        SCREEN_HEIGHT / 2 - 50.0f,
        300.0f,
        300.0f
    };

    // Origin inside the source texture (centre of the texture)
    Vector2 objectOrigin4 = {
        0.0f,
        0.0f
    };

    // FLOWER

        // Whole texture (UV coordinates)
    Rectangle textureArea = {
        // top-left corner
        0.0f, 0.0f,

        // bottom-right corner (of texture)
        static_cast<float>(gFlowerTexture.width),
        static_cast<float>(gFlowerTexture.height)
    };

    // Destination rectangle – centred on gPosition
    Rectangle destinationArea = {
        destinationArea4.x + destinationArea4.width,
        destinationArea4.y,
        static_cast<float>(BEE_DIMENSION/3),
        static_cast<float>(BEE_DIMENSION/3)
    };

    // Origin inside the source texture (centre of the texture)
    Vector2 objectOrigin = {
        0.0f,
        0.0f
    };

    // BEE
        // Whole texture (UV coordinates)
    Rectangle textureArea1 = {
        // top-left corner
        0.0f, 0.0f,

        // bottom-right corner (of texture)
        static_cast<float>(gBeeTexture.width),
        static_cast<float>(gBeeTexture.height)
    };

    // Destination rectangle – centred on gPosition
    Rectangle destinationArea1 = {
        SCREEN_WIDTH / 2.0f - BEE_DIMENSION / 2.0f,
        destinationArea4.y - BEE_DIMENSION - 20.0f,
        static_cast<float>(BEE_DIMENSION),
        static_cast<float>(BEE_DIMENSION)
    };

    // Origin inside the source texture (centre of the texture)
    Vector2 objectOrigin1 = {
        0.0f,
        0.0f
    };

    // Fake Bee
    // Whole texture (UV coordinates)
    Rectangle textureArea2 = {
        // top-left corner
        0.0f, 0.0f,

        // bottom-right corner (of texture)
        static_cast<float>(gFakeBeeTexture.width),
        static_cast<float>(gFakeBeeTexture.height)
    };

    // Destination rectangle – centred on gPosition
    Rectangle destinationArea2 = {
        SCREEN_WIDTH / 2.0f - BEE_DIMENSION / 2.0f,
        destinationArea4.y - BEE_DIMENSION - 20.0f,
        static_cast<float>(BEE_DIMENSION),
        static_cast<float>(BEE_DIMENSION)
    };

    // Origin inside the source texture (centre of the texture)
    Vector2 objectOrigin2 = {
        0.0f,
        0.0f
    };


    // Background Sky
    // Whole texture (UV coordinates)
    Rectangle textureArea3 = {
        // top-left corner
        0.0f, 0.0f,

        // bottom-right corner (of texture)
        static_cast<float>(gDayTexture.width),
        static_cast<float>(gDayTexture.height)
    };

    // Destination rectangle – centred on gPosition
    Rectangle destinationArea3 = {
        0.0f,
        0.0f,
        static_cast<float>(SCREEN_WIDTH),
        static_cast<float>(SCREEN_HEIGHT)
    };

    // Origin inside the source texture (centre of the texture)
    Vector2 objectOrigin3 = {
        0.0f,
        0.0f
    };

    DrawTexturePro(
        gDayTexture, 
        textureArea3, 
        destinationArea3, 
        objectOrigin3, 
        0.0f, 
        WHITE
    );

    if (winner == 1 ) { //player 1 wins lhs

        ClearBackground(ColorFromHex(BG_COLOUR));

        // winner png
        DrawTexturePro( 
            gWinnerTexture, 
            textureArea4, 
            destinationArea4, 
            objectOrigin4, 
            0.0f, 
            WHITE
        );

        //Bee PNG
        DrawTexturePro(
            gBeeTexture, 
            textureArea1, 
            destinationArea1, 
            objectOrigin1, 
            0.0f, 
            WHITE
        );


        EndDrawing();
        return;

    } else if (winner == 2) {

        // winner png
        DrawTexturePro( 
            gWinnerTexture, 
            textureArea4, 
            destinationArea4, 
            objectOrigin4, 
            0.0f, 
            WHITE
        );

        //Bee PNG
        DrawTexturePro(
            gFakeBeeTexture, 
            textureArea2, 
            destinationArea2, 
            objectOrigin2, 
            0.0f, 
            WHITE
        );


        EndDrawing();
        return;

    }

    //rendering Players
    //gXochitl->render();
    gPlayer->render();
    gFakeBee->render();

    //renderings the pons 
    for (int i =0 ; i < gCurrPongs; i++){
        //used chat to figure out why balls were being added offscreen even after deactivated, added check for active
        if (gPong[i].isActive()) {
            gPong[i].render();
        }
    };

    // for (int i = 0; i < NUMBER_OF_TILES;  i++) gTiles[i].render();
    // for (int i = 0; i < NUMBER_OF_BLOCKS; i++) gBlocks[i].render();

    EndDrawing();
}

void shutdown() 
{ 
    CloseWindow();
}

int main(void)
{
    initialise();

    while (gAppStatus == RUNNING)
    {
        processInput();
        update();
        render();
    }

    shutdown();

    return 0;
}
