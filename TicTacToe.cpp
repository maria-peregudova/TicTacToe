#include "TicTacToe.hpp"
#include <algorithm>
#include <cmath>
#include <random>
#include <iostream>

using namespace std;
using namespace std::chrono;

const int MAX_VAL = 1000000;
const int MIN_VAL = -1000000;
const char EMPTY = ' ';
const char HUMAN = 'X';
const char AI = 'O';

TicTacToe::TicTacToe(int s, int w) : size(s), winCondition(w), board(s, vector<char>(s, EMPTY)){
    mt19937_64 rng(1337);
    zobristHuman.assign(size, vector<uint64_t>(size));
    zobristAI.assign(size, vector<uint64_t>(size));
    
    for(int i = 0; i < size; i++){
        for(int j = 0; j < size; j++){
            zobristHuman[i][j] = rng();
            zobristAI[i][j] = rng();
        }
    }
    currentHash = 0;
}


void TicTacToe::makeMove(int r, int c, char figure){
    board[r][c] = figure;
    if(figure == HUMAN){
        currentHash ^= zobristHuman[r][c];
    }
    else if(figure == AI){
        currentHash ^= zobristAI[r][c];
    }
}

void TicTacToe::unmakeMove(int r, int c, char figure){
    if(figure == HUMAN){
        currentHash ^= zobristHuman[r][c];
    }
    else if(figure == AI){
        currentHash ^= zobristAI[r][c];
    }
    board[r][c] = EMPTY;
}


bool TicTacToe::hasNeighbor(int r, int c){     
    for(int i = -1; i <=1; i++){
        for(int j = -1; j <=1; j++){
	    int near_row = r + i;
	    int near_col = c + j;

	    if((near_row >= 0) && (near_row < size) && (near_col >= 0) && (near_col < size)){

	      if(board[near_row][near_col]!=EMPTY){
 		  return true;
 	        }
	    }
        }
    }
    return false;
}

int TicTacToe::evaluateWindow(int r, int c, int dr, int dc) {

    int aiCount = 0;
    int humanCount = 0;
    for(int i = 0; i < winCondition; i++){
        char cell = board[r+ (i * dr)][c+ (i * dc)];
        if(cell == AI){
	    aiCount++;
        }
	else if(cell == HUMAN){
	    humanCount++;
	}
    }
    
    if((aiCount > 0) &&( humanCount > 0)){
        return 0;
    }
    if(aiCount == winCondition){
        return MAX_VAL;
    }
    if(humanCount == winCondition){
        return MIN_VAL;
    }
    
    int openEnds = 0;
    
    int prevR = r - dr;
    int prevC = c - dc;
    
    if((prevR>= 0) &&( prevR < size) && (prevC >= 0) && (prevC < size) && (board[prevR][prevC] == EMPTY)){  
        openEnds++;
    }
    
    int nextR = r + winCondition * dr;
    int nextC = c + winCondition * dc;
    if((nextR >= 0) && (nextR < size )&& (nextC>= 0) && (nextC < size) && (board[nextR][nextC] == EMPTY)){
        openEnds++;
    }

    if(aiCount > 0){

        int score = pow(10, aiCount);
        if(openEnds == 2){
	    score *= 3;
	}
        return score;
    }
    if(humanCount>0){
        int score = -(pow(10, humanCount + 1));
        if(openEnds == 2){
	  score *= 3;
	}
        return score;
    }
    return 0;
}

int TicTacToe::heuristic(){
    int totalScore = 0;
    for(int i = 0; i < size; i++){
        for(int j = 0; j < size; j++){
	  //pionowo
	  if(j <= (size - winCondition)){
	      totalScore += evaluateWindow(i, j, 0, 1);
	  }
	  //poziomo
	  if(i <= (size - winCondition)){
	      totalScore += evaluateWindow(i, j, 1, 0);
	  }
	  //przekątna 1
	  if((i <= (size - winCondition)) && (j <= (size - winCondition))){ 
              totalScore += evaluateWindow(i, j, 1, 1);
	  }
	  //przekatna 2
	  if((i >= (winCondition - 1)) && (j <= (size- winCondition))){ 
              totalScore += evaluateWindow(i, j, -1, 1);
	  }

	}
    }
    return totalScore;
}

int TicTacToe::minimax(int depth, bool isMax, int alpha, int beta){

  if((depth % 4) == 0){
        auto now = steady_clock::now();
        if(duration_cast<milliseconds>(now - startTime).count() > timeLimitMs){
            outOfTime = true;
            return 0;
        }
  }

    int alphaOrig = alpha;

    auto it = transpositionTable.find(currentHash);
    // Taki scenariusz już był rozpatrywany!!!
    if(it != transpositionTable.end() && ( (it->second.depth) >= depth)){
      if(it->second.flag == EXACT){
	  return it->second.value;
      }
      else if(it->second.flag == LOWERBOUND){
	  alpha = max(alpha, it->second.value);
      }
      else if(it->second.flag == UPPERBOUND){
	  beta = min(beta, it->second.value);
      }
      
      if(alpha >= beta){
  	  return it->second.value;
      }
    }

    int score = heuristic();
    // Ktoś wygrał lub weszliśmy za głęboko
    if( (abs(score) >= (MAX_VAL - 100 )) || (depth == 0)){
        return score;
    }
    
    vector<Move> moves;
    for(int i = 0; i < size; i++){
        for(int j = 0; j < size; j++){
            if(board[i][j] == EMPTY && hasNeighbor(i, j)){

	        makeMove(i, j, isMax ? AI : HUMAN);
                int estimate = heuristic();
		
                unmakeMove(i, j, isMax ? AI : HUMAN);
                moves.push_back({i, j, estimate});
            }
        }
    }

    if(moves.empty()){
        return score;
    }

    // Tura gracza MAX
    if(isMax){
        sort(moves.begin(), moves.end(), [](const Move& a, const Move& b) {
            return a.score > b.score;
        });

        int best = -2 * MAX_VAL;
        for(const auto& move : moves){
	  
            makeMove(move.r, move.c, AI);
            int val = minimax(depth - 1, false, alpha, beta);
            unmakeMove(move.r, move.c, AI);

            if(outOfTime){
	        return 0;
            }

	    best = max(best, val);
            alpha = max(alpha, best);

	    if(alpha>= beta){
	        break;
	    }
        }

        if(!outOfTime){
            TTEntry entry;
            entry.value = best;
            entry.depth = depth;

	    if(best <= alphaOrig){
	        entry.flag = UPPERBOUND;
	    }
            else if(best >= beta){
	        entry.flag = LOWERBOUND;
	    }
            else{
	        entry.flag = EXACT;
	    }
            transpositionTable[currentHash] = entry;
        }
       return best;
    }

    //Tura gracz MIN
    else{
        sort(moves.begin(), moves.end(), [](const Move& a, const Move& b) {
            return a.score < b.score;
        });

        int best = 2 * MAX_VAL;
        for(const auto& move : moves){
	  makeMove(move.r, move.c, HUMAN);
            int val = minimax(depth - 1, true, alpha, beta);
            unmakeMove(move.r, move.c, HUMAN);

            if(outOfTime){
	      return 0;
	    }
            best = min(best, val);
            beta = min(beta, best);
            if(alpha>= beta){
	      break;
	    }
        }

        if(!outOfTime){
            TTEntry entry;
            entry.value = best;
            entry.depth = depth;
            if(best <= alphaOrig){
	        entry.flag = UPPERBOUND;
	    }
            else if(best>= beta){
	        entry.flag = LOWERBOUND;
	    }
            else{
	        entry.flag = EXACT;
	    }
            transpositionTable[currentHash] = entry;
        }
	
        return best;
    }
}

void TicTacToe::findBestMove(){
    startTime = steady_clock::now();
    outOfTime = false;
    transpositionTable.clear();
    
    pair<int, int> bestMove = {-1, -1};
    int finalDepth = 0;

    vector<Move> rootMoves;
    for(int i = 0; i < size; i++){
        for(int j = 0; j < size; j++){
	  if((board[i][j] == EMPTY) && (hasNeighbor(i, j) || (i == size / 2 && j == size / 2))){
                makeMove(i, j, AI);
                int est = heuristic();
                unmakeMove(i, j, AI);
		
                rootMoves.push_back({i, j, est});
            }
        }
    }

    for(int depth = 1; depth <= 14; depth++){
      
        int bestVal = -2 * MAX_VAL;
        pair<int, int> currentIterationBestMove = {-1, -1};
        bool completed = true;

        sort(rootMoves.begin(), rootMoves.end(), [](const Move& a, const Move& b) {
            return a.score > b.score;
        });

        for(auto& move : rootMoves){
            makeMove(move.r, move.c, AI);
            int moveVal = minimax(depth - 1, false, -2 * MAX_VAL, 2 * MAX_VAL);
            unmakeMove(move.r, move.c, AI);

            if(outOfTime){
                completed = false;
                break;
            }

            move.score = moveVal;

            if(moveVal > bestVal){
                bestVal = moveVal;
                currentIterationBestMove = {move.r, move.c};
            }
        }

        if(completed){
            bestMove = currentIterationBestMove;
            finalDepth = depth;
        } else {
            break; 
        }
        if(bestVal >= MAX_VAL - 100){
	  break;
	}
    }

    if(bestMove.first!=(-1)){
        makeMove(bestMove.first, bestMove.second, AI);
        //cout << "Bot wybral ruch na glebokosci: " << finalDepth << endl;
    }
}

bool TicTacToe::checkWin(char figure){
    for(int i = 0; i < size; i++){
        for(int j = 0; j < size; j++){
	   if(j <= (size - winCondition )){
                bool win = true;
                for(int k = 0; k < winCondition; k++){
		    if(board[i][j+k] != figure){
		        win = false;
		    }
		}
                if(win){
                    return true;
		}
            }
	   if(i<=(size - winCondition)) {
                bool win = true;
                for(int k = 0; k < winCondition; k++){
		    if(board[i+k][j] != figure){
		        win = false;
		    }
		}
                if(win){
		    return true;
		}
            }
	   if((i <= (size - winCondition)) && (j <= (size - winCondition))){
                bool win = true;
                for(int k = 0; k < winCondition; k++){
		    if(board[i+k][j+k] != figure){
		        win = false;
		    }
		}
                if(win){
		    return true;
		}
            }
	   if((i >= (winCondition - 1)) && (j <= (size - winCondition))){
                bool win = true;
                for(int k = 0; k < winCondition; k++){
		    if(board[i-k][j+k] != figure){
		      win = false;
		    }
		}
                if(win){
		    return true;
		}
            }
        }
    }
    return false;
}

bool TicTacToe::isBoardFull(){
    for(int i = 0; i < size; i++){
        for(int j = 0; j < size; j++){
	  if(board[i][j] == EMPTY){
	      return false;
	  }
        }
    }
    return true;
}
