#include "board.hpp"
#include<iostream>
#include<cctype>
using namespace std;

Board::Board()
{
    reset();
}

void Board::reset()
{
    char startPos[8][8] = {
        {'r', 'n', 'b', 'q', 'k', 'b', 'n', 'r'}, 
        {'p', 'p', 'p', 'p', 'p', 'p', 'p', 'p'}, 
        {'.', '.', '.', '.', '.', '.', '.', '.'},
        {'.', '.', '.', '.', '.', '.', '.', '.'},
        {'.', '.', '.', '.', '.', '.', '.', '.'},
        {'.', '.', '.', '.', '.', '.', '.', '.'},
        {'P', 'P', 'P', 'P', 'P', 'P', 'P', 'P'}, 
        {'R', 'N', 'B', 'Q', 'K', 'B', 'N', 'R'}
    };
    for(int i=0; i<8; i++)
    {
        for(int j=0; j<8; j++)
        {
            b[i][j] = startPos[i][j];
        }
    }

    turn = true;
    wpMove2.assign(8,false);
    bpMove2.assign(8,false);
    wKingMoved = false,bKingMoved = false;
    wRookLMoved = false,wRookRMoved = false;
    bRookLMoved = false,bRookRMoved = false;
}

void Board::print()
{
    for(int i=0; i<8; i++)
    {
        cout<<8-i<<"  ";
        for(int j=0; j<8; j++)
        {
            cout<<b[i][j]<<' ';
        }
        cout<<'\n';
    }
    cout<<"\n   a b c d e f g h\n\n";
}

void Board::makeMove(Move m)
{   
    int sr = m.sr, sc = m.sc, er = m.er, ec = m.ec;

    char piece = b[sr][sc];

    if(turn){
        for(int i=0;i<8;i++) wpMove2[i] = false;
    }
    else{
        for(int i=0;i<8;i++) bpMove2[i] = false;
    }

    //castle
    if(piece == 'K' && sr == 7 && sc ==  4){
        if(ec == 6){
            b[7][7] = '.',b[7][5] = 'R';
        }
        if(ec == 2){
            b[7][0] = '.',b[7][3] = 'R';
        }
    }
    if(piece == 'k' && sr == 0 && sc == 4){
        if(ec == 6){
            b[0][7] = '.',b[0][5] = 'r';
        }
        if(ec == 2){
            b[0][0] = '.',b[0][3] = 'r';
        }
    }

    //en pass
    if((piece == 'P' || piece == 'p') && abs(sc - ec) == 1 && b[er][ec] == '.') {
        b[sr][ec] = '.';
    }

    b[er][ec] = piece;
    b[sr][sc] = '.';

    //update
    if(piece == 'K') wKingMoved = true;
    if(piece == 'k') bKingMoved = true;
    if(piece == 'R' && sr == 7 && sc == 0) wRookLMoved = true;
    if(piece == 'R' && sr == 7 && sc == 7) wRookRMoved = true;
    if(piece == 'r' && sr == 0 && sc == 0) bRookLMoved = true;
    if(piece == 'r' && sr == 0 && sc == 7) bRookRMoved = true;

    if(piece == 'P' && abs(sr - er) == 2) wpMove2[sc] = true;
    if(piece == 'p' && abs(sr - er) == 2) bpMove2[sc] = true;

    //pawn prom
    if(piece == 'P' && er == 0){
        b[er][ec] = (m.promo != '\0') ? toupper(m.promo) : 'Q';
    }
    if(piece == 'p' && er == 7){
        b[er][ec] = (m.promo != '\0') ? tolower(m.promo) : 'q';
    }

    turn = !turn;
}

bool Board::isInside(int row, int col)
{
    return (row>=0 && row<8 && col>=0 && col<8);
}

bool Board::isEmpty(int row, int col)
{
    if(!isInside(row, col))return 0;
    return b[row][col] == '.';
}

char Board::getPiece(int row, int col)
{
    if(!isInside(row, col))return '\0';
    return b[row][col];
}

void Board::setPiece(int row, int col, char piece)
{
    if(!isInside(row, col))return;
    b[row][col] = piece;
}

int Board::sgn(int x)//priv
{
    return (x>0) - (x<0);
}

bool Board::isBlack(pair<int, int>s)
{
    char c = b[s.first][s.second];
    return c>='a' && c<='z';
}

bool Board::isWhite(pair<int, int>s)
{
    char c = b[s.first][s.second];
    return c>='A' && c<= 'Z';
}

bool Board::isTeam(pair<int, int>a, pair<int, int>b)
{
    if(isBlack(a) && isBlack(b))return 1;
    if(isWhite(a) && isWhite(b))return 1;
    return 0;
}

bool Board::isBlack(char c)
{
    return c >= 'a' && c <= 'z';
}

bool Board::isWhite(char c)
{
    return c >= 'A' && c <= 'Z';
}

bool Board::isTeam(char a,char b)
{
    return (isBlack(a) && isBlack(b)) || (isWhite(a) && isWhite(b));
}

bool Board::isValidKnightMove(Move m)
{
    int sr = m.sr, sc = m.sc, er = m.er, ec = m.ec;
    if(isTeam({sr, sc}, {er, ec}))return 0;
    return (abs(sr-er)==2 && abs(sc-ec)==1) || (abs(sr-er)==1 && abs(sc-ec)==2);
}

bool Board::isValidBishopMove(Move m)
{
    int sr = m.sr, sc = m.sc, er = m.er, ec = m.ec;
    if(!(abs(sr-er) == abs(sc-ec)))return 0;
    if(sr == er && sc == ec)return 0;
    int dr = er-sr;
    int dc = ec-sc;
    int delr = sgn(dr);
    int delc = sgn(dc);
    int r, c;
    r = sr + delr;
    c = sc + delc;
    while(r != er || c != ec)
    {
        if(b[r][c] != '.')return 0;
        r+=delr;
        c+=delc;
    }
    return !isTeam({sr, sc}, {er, ec}) || b[er][ec] == '.';
}

bool Board::isValidRookMove(Move m)
{
    int sr = m.sr, sc = m.sc, er = m.er, ec = m.ec;
    if(!(sr==er || sc==ec))return 0;
    if(sr==er && sc==ec)return 0;
    int dr, dc;
    if(sr==er)
    {
        dc = sgn(ec-sc);
        dr=0;
    }
    else
    {
        dr = sgn(er-sr);
        dc=0;
    }

    int r=sr+dr, c = sc+dc;
    while(!(r==er && c==ec))
    {
        if(b[r][c] != '.')return 0;
        r+=dr;
        c+=dc;
    }
    return !isTeam({sr, sc}, {er, ec}) || b[er][ec] == '.';
}

bool Board::isValidQueenMove(Move m)
{
    return isValidBishopMove(m) || isValidRookMove(m);
}

bool Board::isValidKingMove(Move m)
{
    int sr = m.sr, sc = m.sc, er = m.er, ec = m.ec;
    if((sr == er && sc == ec) || isTeam({sr,sc},{er,ec})) return false;
    if(abs(er-sr) <= 1 && abs(ec-sc) <= 1) return true;

    //castling  
    char piece = b[sr][sc];
    bool black = isBlack(piece);

    if(black && sr == 0 && sc == 4 && er == 0 && !bKingMoved){
        if(ec == 6 && !bRookRMoved){
            if(b[0][5] == '.' && b[0][6] == '.' && b[0][7] == 'r'){
                if(!isInCheck(false)){
                    Board temp = *this;
                    temp.b[0][5] = 'k';temp.b[0][4] = '.';
                    if(!temp.isInCheck(false)) return true;
                }
            }
        }
        if(ec == 2 && !bRookLMoved && b[0][1] == '.' && b[0][2] == '.' && b[0][3] == '.' && b[0][0] == 'r'){
            if(!isInCheck(false)){
                Board temp = *this;
                temp.b[0][3] = 'k';temp.b[0][4] = '.';
                if(!temp.isInCheck(false)) return true;
            }
        }
    }

    if(!black && sr == 7 && sc == 4 && er == 7 && !wKingMoved){
        if(ec == 6 && !wRookRMoved){
            if(b[7][5] == '.' && b[7][6] == '.' && b[7][7] == 'R'){
                if(!isInCheck(true)){
                    Board temp = *this;
                    temp.b[7][5] = 'K';temp.b[7][4] = '.';
                    if(!temp.isInCheck(true)) return true;
                }
            }
        }
        if(ec == 2 && !wRookLMoved){
            if(b[7][1] == '.' && b[7][2] == '.' && b[7][3] == '.' && b[7][0] == 'R'){
                if(!isInCheck(true)){
                    Board temp = *this;
                    temp.b[7][3] = 'K';temp.b[7][4] =  '.';   
                    if(!temp.isInCheck(true)) return true;
                }
            }
        }
    }

    return false;
}

bool Board::isValidPawnMove(Move m)
{
    int dr, dc;
    dr = m.er - m.sr;
    dc = m.ec - m.sc;
    char pawn = b[m.sr][m.sc];
    char dest = b[m.er][m.ec];
    int dir, sr;

    bool black = isBlack(pawn);

    if(black)
    {
        sr = 1;
        dir = 1;
    }
    else
    {
        sr = 6;
        dir = -1;
    }

    if(dc == 0 && dr == dir && dest == '.')
    {
        return true;
    }

    if(m.sr == sr && dr == 2*dir && dc==0  && b[m.sr + dir][m.sc] == '.' && dest == '.')
    {
        return true;
    }

    if(dest != '.' && dr == dir && abs(dc) == 1)
    {
        if(isTeam(pawn, dest))return false;
        return true;
    }

    //enpassant

    if(dr == dir && abs(dc) == 1 && dest == '.')
    {
        if(isTeam(pawn,b[m.sr][m.ec])) return false;
        if(black && wpMove2[m.ec] && m.sr == 4)
        {
            return true;
        }
        if(!black && bpMove2[m.ec] && m.sr == 3)
        {
            return true;
        }
    }

    return false;
}

bool Board::isInCheck(bool colour)// false = black, true = white
{
    int dr[4] = {0, 0, 1, -1};
    int dc[4] = {1, -1, 0, 0};
    int r, c;
    char search, ek;
    if(colour)
    {
        search = 'K';
        ek = 'k';
    }
    else
    {
        search = 'k';
        ek = 'K';
    }
    bool flag=0;
    for(int i=0; i<8; i++)
    {
        for(int j=0; j<8; j++)
        {
            if(b[i][j] == search)
            {
                r = i;
                c = j;
                flag = 1;
                break;
            }
        }
        if(flag)break;
    }

    int ur=r, uc=c;
    for(int i=0; i<4; i++)
    {
        int nr = r + dr[i];
        int nc = c + dc[i];
        if(nr>=0 && nr<8 && nc>=0 && nc<8)
        {
            if(b[nr][nc] == ek)return true;
        }
    }

    if(colour)
    {
        if(r-1 >=0 && r-1 <8 && c-1 >=0 && c-1<8)
        {
            if(b[r-1][c-1] == 'p')return true;
        }
        if(r-1>=0 && r-1<8 && c+1>=0 && c+1<8)
        {
            if(b[r-1][c+1] == 'p')return true;
        }
    }

    else
    {
        if(r+1 >=0 && r+1 <8 && c-1 >=0 && c-1<8)
        {
            if(b[r+1][c-1] == 'P')return true;
        }
        if(r+1>=0 && r+1<8 && c+1>=0 && c+1<8)
        {
            if(b[r+1][c+1] == 'P')return true;
        }
    }

    for(int i=0; i<4; i++)
    {
        r = ur + dr[i];
        c = uc + dc[i];
        while(r>=0 && r<8 && c>=0 && c<8)
        {
            char p = b[r][c];
            if(p != '.' && isTeam(p, search))break;
            if(p != '.' && !isTeam(p, search))
            {
                if(colour)
                {
                    if(p == 'p' || p == 'n' || p == 'b' || p == 'k')break;
                    if(p == 'q' || p == 'r')return true;
                }
                else
                {
                    if(p == 'P' || p == 'N' || p == 'B' || p == 'K')break;
                    if(p == 'Q' || p == 'R')return true;
                }
            }
            r += dr[i];
            c += dc[i];
        }
    }
    r=ur;
    c=uc;

    int dgr[4] = {1, 1, -1, -1};
    int dgc[4] = {-1, 1, -1, 1};

    for(int i=0; i<4; i++)
    {
        int nr = r + dgr[i];
        int nc = c + dgc[i];
        if(nr>=0 && nr<8 && nc>=0 && nc<8)
        {
            if(b[nr][nc] == ek)return true;
        }
    }

    for(int i=0; i<4; i++)
    {
        r = ur + dgr[i];
        c = uc + dgc[i];

        while(r>=0 && r<8 && c>=0 && c<8)
        {
            char p = b[r][c];
            if(p != '.' && isTeam(p, search))break;
            if(p!= '.' && !isTeam(p, search))
            {
                if(colour)
                {
                    if(p == 'r' || p == 'n' || p == 'k' || p == 'p')break;
                    if(p == 'q' || p == 'b')return true;
                }
                else
                {
                    if(p == 'R' || p == 'N' || p == 'K' || p == 'P')break;
                    if(p == 'Q' || p == 'B')return true;
                }
            }
            r += dgr[i];
            c += dgc[i];
        }
    }
    r=ur;
    c=uc;

    int dnr[8] = {-2, -2, -1, -1, 1, 1, 2, 2};
    int dnc[8] = {-1, 1, -2, 2, -2, 2, -1, 1};

    for(int i=0; i<8; i++)
    {
        int nr = r + dnr[i];
        int nc = c + dnc[i];
        if(nr>=0 && nr<8 && nc>=0 && nc<8)
        {
            if(colour)
            {
                if(b[nr][nc] == 'n')return true;
            }
            else if(b[nr][nc] == 'N')return true;
        }
    }

    return false;
}

bool Board::isLegal(Move m)
{   
    int sr = m.sr, sc = m.sc, er = m.er, ec = m.ec;
    if(sr == er && sc == ec)return false;
    if(!isInside(sr,sc) || !isInside(er,ec)) return false;
    if(b[er][ec] == 'k' || b[er][ec] == 'K')return false;

    char piece = b[sr][sc];
    if(piece == '.') return false;
    if(isTeam(piece,b[er][ec]))return false;
    if(turn != isWhite(piece)) return false;

    bool valid = false;

    switch(piece)
    {
        case 'R': case 'r': valid = isValidRookMove(m);break;
        case 'N': case 'n': valid = isValidKnightMove(m);break;
        case 'B': case 'b': valid = isValidBishopMove(m);break;
        case 'Q': case 'q': valid = isValidQueenMove(m);break;
        case 'K': case 'k': valid = isValidKingMove(m);break;
        case 'P': case 'p': valid = isValidPawnMove(m);break;
        default: return false;
    }

    if(!valid)return false;

    Board temp = *this;

    bool colour = isWhite(piece);
    colour = isWhite(piece);

    temp.b[er][ec] = temp.b[sr][sc];
    temp.b[sr][sc] = '.';

    if((piece == 'P' || piece == 'p') && sc != ec && b[er][ec] == '.')
    {
        temp.b[sr][ec] = '.';
    }
    
    if(temp.isInCheck(colour))return false;
    return valid;
}

bool Board::isCheckMate()
{
    return generateLegalMoves().empty() && isInCheck(turn);
}

bool Board::isStaleMate()
{
    return generateLegalMoves().empty() && !isInCheck(turn);
}

vector<Move> Board::generateLegalMoves()
{
    vector<Move> moves;
    moves.reserve(40);

    int dr[4] = {0,0,1,-1};
    int dc[4] = {1,-1,0,0};
    
    int dgr[4] = {1,1,-1,-1};
    int dgc[4] = {-1,1,-1,1};

    int dnr[8] = {-2,-2,-1,-1,1,1,2,2};
    int dnc[8] = {-1,1,-2,2,-2,2,-1,1};

    for(int sr=0;sr<8;sr++)
    {
        for(int sc=0;sc<8;sc++)
        {
            char p = b[sr][sc];
            if(p == '.' || turn != isWhite(p)) continue;

            if(p == 'Q' || p == 'R' || p == 'q' || p == 'r')
            {
                for(int i=0;i<4;i++)
                {
                    int r = sr + dr[i],c = sc + dc[i];
                    while(isInside(r,c))
                    {
                        if(b[r][c] == '.')
                        {
                            if(isLegal({sr,sc,r,c})) moves.push_back({sr,sc,r,c});
                        }
                        else
                        {
                            if(!isTeam({sr,sc},{r,c}) && isLegal({sr,sc,r,c})) moves.push_back({sr,sc,r,c});
                            break;
                        }
                    
                        r += dr[i],c += dc[i];
                    }
                }
            }

            if(p == 'Q' || p == 'B' || p == 'q' || p == 'b')
            {
                for(int i=0;i<4;i++)
                {
                    int r = sr + dgr[i],c = sc + dgc[i];
                    while(isInside(r,c))
                    {   
                        if(b[r][c] == '.')
                        {
                            if(isLegal({sr,sc,r,c})) moves.push_back({sr,sc,r,c});
                        }
                        else
                        {
                            if(!isTeam({sr,sc},{r,c}) && isLegal({sr,sc,r,c})) moves.push_back({sr,sc,r,c});
                            break;
                        }
                    
                        r += dgr[i],c += dgc[i];
                    }
                }
            }

            if(p == 'N' || p == 'n')
            {
                for(int i=0;i<8;i++)
                {
                    int r = sr + dnr[i],c = sc + dnc[i];
                    if(isLegal({sr,sc,r,c})) moves.push_back({sr,sc,r,c});
                }
            }

            if(p == 'K' || p == 'k')
            {
                for(int i=0;i<4;i++)
                {
                    int r = sr + dr[i],c = sc + dc[i];
                    if(isLegal({sr,sc,r,c})) moves.push_back({sr,sc,r,c});

                    r = sr + dgr[i],c = sc + dgc[i];
                    if(isLegal({sr,sc,r,c})) moves.push_back({sr,sc,r,c});
                }
                
                if(sc == 4)
                {
                    if(isLegal({sr,sc,sr,sc + 2})) moves.push_back({sr,sc,sr,sc + 2});
                    if(isLegal({sr,sc,sr,sc - 2})) moves.push_back({sr,sc,sr,sc - 2});
                }
            }

            if(p == 'P' || p == 'p')
            {
                int dir = (isWhite(p) ? -1 : 1);
                int pRow = (isWhite(p) ? 0 : 7);

                Move pos[4] = {
                    {sr,sc,sr + dir,sc},
                    {sr,sc,sr + 2*dir,sc},
                    {sr,sc,sr + dir,sc - 1},
                    {sr,sc,sr + dir,sc + 1}
                };

                for(Move m : pos)
                {
                    if(isLegal(m))
                    {
                        if(m.er == pRow)
                        {
                            for(char pPiece : {'Q','R','N','B'})
                            {
                                m.promo = (isWhite(p) ? pPiece : tolower(pPiece));
                                moves.push_back(m);
                            }
                        }
                        else
                        {
                            moves.push_back(m);
                        }
                    }
                }
            }
        }
    }

    return moves;
}