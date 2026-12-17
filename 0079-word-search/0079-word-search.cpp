class Solution {
public:
    bool finder(vector<vector<char>>& board, string &word,int i,int j,int idx){
        int m=board.size();
        int n=board[0].size();
        if(idx==word.length())  return true;
        if(i<0||j<0||i>=m||j>=n||board[i][j]=='$') return false;
        if(board[i][j]!=word[idx]) return false;
        char temp=board[i][j];
        board[i][j]='$';
        bool found=finder(board,word,i+1,j,idx+1)||
                   finder(board,word,i-1,j,idx+1)||
                   finder(board,word,i,j-1,idx+1)||
                   finder(board,word,i,j+1,idx+1);
        board[i][j]=temp;
        return found;
    }
    bool exist(vector<vector<char>>& board, string word) {
        int m=board.size();
        int n=board[0].size();
        for(int i=0;i<m;i++){
            for(int j=0;j<n;j++){
                if(board[i][j]==word[0] && finder(board,word,i,j,0)){
                    return true;
                }
            }
        }
        return false;
    }
};
