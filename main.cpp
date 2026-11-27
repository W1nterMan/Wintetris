#include <iostream>
#include <string>
#include <chrono>
#include <thread>
#include <vector>

struct Block{

    private:
    std::string face;
    int number;
    void regenerateFace(){
        if (number > 9 || number < 1){
            face = " . "; 
            return;   
        }

        face = "[" + std::to_string(number) + "]";
    }

    public:
    Block(int number){
        //face with number emulating color'
        this->number = number;
        regenerateFace();
    }

    Block(){
        //empty face
        face = "[ ]";
    }

    void SetNumber(int number){
        this->number = number;
        regenerateFace();   
    }

    std::string GetFace(){
        return face;
    }
};

enum PieceType{
  BLOCK = 1,
  LINE = 2,
  SQUARE = 3      
};

enum RotationSide{
    LEFT = 1,
    UP = 2,
    RIGHT = 3,
    DOWN = 4
};

struct PieceInstruction{
    std::vector<int> steps;

    enum MoveDirection{
        LEFT = 1,
        UP = 2,
        RIGHT = 3,
        DOWN = 4
    };

    static std::vector<std::vector<int>> translateIntoCartesianMoves(std::vector<int> steps){
        auto translatedSteps = std::vector<std::vector<int>> {};
        for (size_t i = 0; i < steps.size(); i++){
                switch (steps[i])
                {
                case LEFT:
                    translatedSteps.push_back(std::vector<int> {-1,0});
                    break;

                case UP:
                    translatedSteps.push_back(std::vector<int> {0,-1});
                    break;

                case RIGHT:
                    translatedSteps.push_back(std::vector<int> {1,0});
                    break;

                case DOWN:
                    translatedSteps.push_back(std::vector<int> {0,1});
                    break;

                default:
                    std::cerr << "Non existent move direction for piece instruction.";
                    std::exit(1);
            }
        }

        return translatedSteps;
    };
    
    PieceInstruction(std::vector<int> instruction){
        if (instruction.size() > 5){
            std::cerr << "You have instructed instruction with more than 5 moves.";
            std::exit(1);
        }

        steps = instruction;
    }
};

struct Piece{
    public:
    int type;
    int number;
    int rotation;
    int x;
    int y;
    PieceInstruction& instruction;

    Piece(int type, int number): instruction(getInstructionByType(type)){
        this->type = type;
        this->number = number;
        this->x = 4;
        this->y = 0;
        this->rotation = DOWN;
    }

    private:
        PieceInstruction& getInstructionByType(int type){

            static PieceInstruction _knightInstruction = PieceInstruction({UP,UP,LEFT});
            static PieceInstruction _testLeftLineInstruction = PieceInstruction({LEFT,LEFT,LEFT});

            switch (type)
            {
            case LINE:
                return _testLeftLineInstruction;
            default:
                std::cerr << "Unknown piece to get instruction for.";
                std::exit(1);
            }
        }
    

};

struct Field{
    private:
    static constexpr int height = 20;
    static constexpr int lenght = 10;
    Block tiles[height][lenght];
    Piece activePiece = Piece(LINE, 5);

    public:
    Field(){
        for (auto& y : tiles)
        {
            for (auto& x : y) {
                //0 is a whitespace special number
                x.SetNumber(0);
            }
        }
    }

    void descentActivePiece(){
        if (activePiece.y+1 >= height){
            std::exit(2);
        }

        activePiece.y += 1;
    }

    Block& getBlock(int x, int y){
        return tiles[y][x];
    }

    std::vector<int> rotatePieceInstruction(Piece& piece){
        std::vector<int> rotatedInstruction {};


        //TODO: this shit could be done much easier using actual brains, change!!!!!
        switch (piece.rotation)
        {
        case UP:
            for (auto& step : piece.instruction.steps)
            {
                //pieces stated defaultly up, so nothing is done.
            }
            break;
        case LEFT:
            for (auto& step : piece.instruction.steps)
            {
                switch (step)
                {
                case LEFT: 
                    rotatedInstruction.push_back(DOWN);
                    break;
                case UP: 
                    rotatedInstruction.push_back(LEFT);
                    break;
                case RIGHT: 
                    rotatedInstruction.push_back(UP);
                    break;
                case DOWN: 
                    rotatedInstruction.push_back(RIGHT);
                    break;
                default:
                    break;
                }
            }
            break;
        case RIGHT:
            for (auto& step : piece.instruction.steps)
            {
                switch (step)
                {
                case LEFT: 
                    rotatedInstruction.push_back(UP);
                    break;
                case UP: 
                    rotatedInstruction.push_back(RIGHT);
                    break;
                case RIGHT: 
                    rotatedInstruction.push_back(DOWN);
                    break;
                case DOWN: 
                    rotatedInstruction.push_back(LEFT);
                    break;
                default:
                    break;
                }
            }
            break;
            
        case DOWN:
            for (auto& step : piece.instruction.steps)
            {
                switch (step)
                {
                case LEFT: 
                    rotatedInstruction.push_back(RIGHT);
                    break;
                case UP: 
                    rotatedInstruction.push_back(DOWN);
                    break;
                case RIGHT: 
                    rotatedInstruction.push_back(RIGHT);
                    break;
                case DOWN: 
                    rotatedInstruction.push_back(DOWN);
                    break;
                default:
                    break;
                }
            }
            break;
        default:
            break;
        }
        return rotatedInstruction;
    }

    void drawPiece(int x, int y, std::vector<int> instructions, int number){
        auto cartesianInstrucions = PieceInstruction::translateIntoCartesianMoves(instructions);

        for (auto& step : cartesianInstrucions)
        {
            Block& block = getBlock(x + step[0], y + step[1]);
            block.SetNumber(number+2);
        }
        
    }

    void clearBoard() {
        for (auto& row : tiles) {
            for (auto& block : row) {
                block.SetNumber(0);
            }
        }
    }

    void draw(){
        std::cout << "\033[H"; //clear terminal

        clearBoard();
        
        //draw falling piece
        Block& originBlock = getBlock(activePiece.x, activePiece.y);

        originBlock.SetNumber(activePiece.number);
        auto rotatedInstructions = rotatePieceInstruction(activePiece);
        drawPiece(activePiece.x, activePiece.y, rotatedInstructions, activePiece.number);
        
        //draw field
        for (auto& y : tiles)
        {
            std::cout << "|";
            for (auto& x : y) {
                std::cout << x.GetFace();
            }
            std::cout << "|" << std::endl;
        }
        
    }

    
    
};

int main(){
    Field field;

    std::cout << "\033[2J\033[H"; //head to beggining

    while(true){
        field.draw();
        std::this_thread::sleep_for(std::chrono::seconds(1));
        field.descentActivePiece();
    }

    

}