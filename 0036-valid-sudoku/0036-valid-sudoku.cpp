class Solution {
public:
    bool isValidSudoku(vector<vector<char>>& board) {
        unordered_set<string> st;

        for(int i = 0; i < 9; i++){
            for(int j = 0; j < 9; j++){

                // Empty cells do not need validation.
                if(board[i][j] == '.')  continue;

                string row = string(1, board[i][j]) + "in row" + to_string(i);
                string col = string(1, board[i][j]) + "in col" + to_string(j);
                int box = (i / 3)* 3 + (j / 3);
                string subbox = string(1, board[i][j]) + "in sub-box" + to_string(box);

                if(st.find(row) != st.end() ||
                   st.find(col) != st.end() ||
                   st.find(subbox) != st.end()){
                        return false;   //above string already exist in set
                   }
                //insert the string in set
                st.insert(row);
                st.insert(col);
                st.insert(subbox);

            }
        }
        return true;
    }
};