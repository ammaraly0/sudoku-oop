#include <bits/stdc++.h>
using namespace std;
int board[9][9];
bool ok(int r,int c,int n){
 for(int i=0;i<9;i++) if(board[r][i]==n||board[i][c]==n) return false;
 int br=r-r%3, bc=c-c%3;
 for(int i=0;i<3;i++) for(int j=0;j<3;j++) if(board[br+i][bc+j]==n) return false;
 return true;
}
bool solve(){
 for(int r=0;r<9;r++) for(int c=0;c<9;c++) if(!board[r][c]){
  for(int n=1;n<=9;n++) if(ok(r,c,n)){board[r][c]=n; if(solve()) return true; board[r][c]=0;}
  return false;
 }
 return true;
}
int countSolutions(int limit=2){
 int cnt=0;
 function<void()> go=[&](){
  if(cnt>=limit) return;
  for(int r=0;r<9;r++) for(int c=0;c<9;c++) if(!board[r][c]){
   for(int n=1;n<=9;n++) if(ok(r,c,n)){board[r][c]=n; go(); board[r][c]=0;}
   return;
  }
  cnt++;
 };
 go(); return cnt;
}
int main(){
 mt19937 rng(random_device{}());
 // fill a full board
 function<bool()> fill=[&](){
  for(int r=0;r<9;r++) for(int c=0;c<9;c++) if(!board[r][c]){
   vector<int> nums{1,2,3,4,5,6,7,8,9}; shuffle(nums.begin(),nums.end(),rng);
   for(int n:nums) if(ok(r,c,n)){board[r][c]=n; if(fill()) return true; board[r][c]=0;}
   return false;
  }
  return true;
 };
 fill();
 int puzzle[9][9]; memcpy(puzzle,board,sizeof board);
 // remove cells, keep unique solution (medium ~48)
 vector<pair<int,int>> cells;
 for(int r=0;r<9;r++) for(int c=0;c<9;c++) cells.emplace_back(r,c);
 shuffle(cells.begin(),cells.end(),rng);
 int removed=0;
 for(auto [r,c]:cells){
  if(removed>=48) break;
  int keep=board[r][c]; board[r][c]=0;
  if(countSolutions()==1) removed++; else board[r][c]=keep;
 }
 memcpy(puzzle,board,sizeof board);
 for(int r=0;r<9;r++){for(int c=0;c<9;c++) cout<<(puzzle[r][c]?char('0'+puzzle[r][c]):'.')<<' '; cout<<'\n';}
 cout<<"\nSolution:\n"; solve();
 for(int r=0;r<9;r++){for(int c=0;c<9;c++) cout<<board[r][c]<<' '; cout<<'\n';}
}
