class Solution {
public:
    bool issafe(vector<vector<char>>& board,int row,int col,char dig){
        for(int i=0;i<9;i++){
            if(board[i][col]==dig){
                return false;
            }
        }
        for(int j=0;j<9;j++){
            if(board[row][j]==dig){
                return false;
            }
        }
        int srow=(row/3)*3;
        int scol=(col/3)*3;
        for(int i=srow;i<=srow+2;i++){
            for(int j=scol;j<=scol+2;j++){
                if(board[i][j]==dig){
                    return false;
                }
            }
        }
        return true;
    }
    bool helper(vector<vector<char>>& board,int row,int col){
        if(row==9){
            return true;
        }
        int nxtrow=row,nxtcol=col+1;
        if(nxtcol==9){
            nxtrow=row+1;
            nxtcol=0;
        }
        if(board[row][col]!='.'){
            return helper(board,nxtrow,nxtcol);
        }
        for(char dig='1';dig<='9';dig++){
            if(issafe(board,row,col,dig)){
                board[row][col]=dig;
                if(helper(board,nxtrow,nxtcol)){
                    return true;
                }
                 board[row][col]='.';
            }
           
        }
        return false;
    }
    void solveSudoku(vector<vector<char>>& board) {
        int row=0,col=0;
        helper(board,row,col);
    }
};