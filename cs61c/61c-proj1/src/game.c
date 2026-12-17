#include "game.h"

#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "snake_utils.h"

/* Helper function definitions */
static void set_board_at(game_t *game, unsigned int row, unsigned int col, char ch);
static bool is_tail(char c);
static bool is_head(char c);
static bool is_snake(char c);
static char body_to_tail(char c);
static char head_to_body(char c);
static unsigned int get_next_row(unsigned int cur_row, char c);
static unsigned int get_next_col(unsigned int cur_col, char c);
static void find_head(game_t *game, unsigned int snum);
static char next_square(game_t *game, unsigned int snum);
static void update_tail(game_t *game, unsigned int snum);
static void update_head(game_t *game, unsigned int snum);

/* Task 1 */
game_t *create_default_game() {
  // TODO: Implement this function.
  game_t* game=malloc(sizeof(game_t));
  game->num_rows=18;
  char** place=malloc(sizeof(char*)*18);
  for(int i=0;i<18;i++){
    char* r=malloc(sizeof(char)*22);
    if(i==0||i==17){
      for(int j=0;j<20;j++){
        r[j]='#';
      }
    }
    else{
      r[0]='#';
      for(int j=1;j<20;j++){
        r[j]=' ';
      }
      r[19]='#';
    }
    r[20]='\n';
    r[21]='\0';
    place[i]=r;

  }
  game->board=place;
  game->num_snakes=1;
  game->board[2][2]='d';
  game->board[2][3]='>';
  game->board[2][4]='D';
  game->board[2][9]='*';

  game->snakes=malloc(sizeof(snake_t)*1);
  game->snakes[0].tail_row = 2;
  game->snakes[0].tail_col = 2;
  game->snakes[0].head_row = 2;
  game->snakes[0].head_col = 4;
  game->snakes[0].live = true;


  return game;
}

/* Task 2 */
void free_game(game_t *game) {
  // TODO: Implement this function.
  for(int i=0;i<game->num_rows;i++){
    free(game->board[i]);
  }
  free(game->board);
  free(game->snakes);
  free(game);

  return;

}

/* Task 3 */
void print_board(game_t *game, FILE *fp) {
  // TODO: Implement this function.
  for(int i=0;i<game->num_rows;i++){
    char* row=game->board[i];
    fprintf(fp,"%s",row);
  }
  return;
}

/*
  Saves the current game into filename. Does not modify the game object.
  (already implemented for you).
*/
void save_board(game_t *game, char *filename) {
  FILE *f = fopen(filename, "w");
  print_board(game, f);
  fclose(f);
}

/* Task 4.1 */

/*
  Helper function to get a character from the board
  (already implemented for you).
*/
char get_board_at(game_t *game, unsigned int row, unsigned int col) { return game->board[row][col]; }

/*
  Helper function to set a character on the board
  (already implemented for you).
*/
static void set_board_at(game_t *game, unsigned int row, unsigned int col, char ch) {
  game->board[row][col] = ch;
}

/*
  Returns true if c is part of the snake's tail.
  The snake consists of these characters: "wasd"
  Returns false otherwise.
*/
static bool is_tail(char c) {
  // TODO: Implement this function.
  if(c=='w'||c=='a'||c=='s'||c=='d')
  return true;
  else{
    return false;
  }
}

/*
  Returns true if c is part of the snake's head.
  The snake consists of these characters: "WASDx"
  Returns false otherwise.
*/
static bool is_head(char x) {
  // TODO: Implement this function.
  if(x=='W'||x=='A'||x=='S'||x=='D'||x=='x'){
    return true;
  }
  return false;
}

/*
  Returns true if c is part of the snake.
  The snake consists of these characters: "wasd^<v>WASDx"
*/
static bool is_snake(char c) {
  // TODO: Implement this function.
  if(c=='w'||c=='a'||c=='s'||c=='d'||c=='W'||c=='A'||c=='S'||c=='D'||c=='x'||c=='^'||c=='<'||c=='>'||c=='v'){
    return true;
  }
  else{
    return false;
  }
  return true;
}

/*
  Converts a character in the snake's body ("^<v>")
  to the matching character representing the snake's
  tail ("wasd").
*/
static char body_to_tail(char c) {
  // TODO: Implement this function.
  char body;
  switch(c){
    case '^':body='w';
      break;
    case '<':body='a';
      break;
    case '>':body='d';
      break;
    case 'v':body='s';
      break;
    default:
    body='?';
  }
  return body;
}

/*
  Converts a character in the snake's head ("WASD")
  to the matching character representing the snake's
  body ("^<v>").
*/
static char head_to_body(char c) {
  // TODO: Implement this function.
  switch (c) {
    case 'W':
      return '^';
    case 'A':
      return '<';
    case 'D':
      return '>';
    case 'S':
      return 'v';
    default:
      return ' ';
  }

}

/*
  Returns cur_row + 1 if c is 'v' or 's' or 'S'.
  Returns cur_row - 1 if c is '^' or 'w' or 'W'.
  Returns cur_row otherwise.
*/
static unsigned int get_next_row(unsigned int cur_row, char c) {
  // TODO: Implement this function.
    if (c=='^'||c=='W'||c=='w'){
      return cur_row-1;
    }
    else if(c=='v'||c=='s'||c=='S'){
      return cur_row+1;
    }
  return cur_row;
}

/*
  Returns cur_col + 1 if c is '>' or 'd' or 'D'.
  Returns cur_col - 1 if c is '<' or 'a' or 'A'.
  Returns cur_col otherwise.
*/
static unsigned int get_next_col(unsigned int cur_col, char c) {
  // TODO: Implement this function.
  if(c=='>'||c=='d'||c=='D'){
    return cur_col+1;
  }
  else if(c=='<'||c=='a'||c=='A'){
    return cur_col-1;
  }
  return cur_col;
}

/*
  Task 4.2

  Helper function for update_game. Return the character in the cell the snake is moving into.

  This function should not modify anything.
*/
static char next_square(game_t *game, unsigned int snum) {
  // TODO: Implement this function.
  unsigned int h_r,h_c,n_r,n_c;
  h_r=game->snakes[snum].head_row;
  h_c=game->snakes[snum].head_col;
  char h=get_board_at(game,h_r,h_c);
  n_r=get_next_row(h_r,h);
  n_c=get_next_col(h_c,h);
  
  char get=get_board_at(game,n_r,n_c);
  
  return get;
}

/*
  Task 4.3

  Helper function for update_game. Update the head...

  ...on the board: add a character where the snake is moving

  ...in the snake struct: update the row and col of the head

  Note that this function ignores food, walls, and snake bodies when moving the head.
*/
static void update_head(game_t *game, unsigned int snum) {
  // TODO: Implement this function.
  unsigned int h_r,h_c,n_r,n_c;
  h_r=game->snakes[snum].head_row;
  h_c=game->snakes[snum].head_col;
  char get=get_board_at(game,h_r,h_c);
  char body=head_to_body(get);

  n_r=get_next_row(h_r,get);
  n_c=get_next_col(h_c,get);

  set_board_at(game,h_r,h_c,body);
  set_board_at(game,n_r,n_c,get);

  game->snakes[snum].head_row=n_r;
  game->snakes[snum].head_col=n_c;

  return;
}

/*
  Task 4.4

  Helper function for update_game. Update the tail...

  ...on the board: blank out the current tail, and change the new
  tail from a body character (^<v>) into a tail character (wasd)

  ...in the snake struct: update the row and col of the tail
*/
static void update_tail(game_t *game, unsigned int snum) {
  // TODO: Implement this function.
  unsigned int h_r,h_c,n_r,n_c;
  h_r=game->snakes[snum].tail_row;
  h_c=game->snakes[snum].tail_col;
  char get=get_board_at(game,h_r,h_c);


  n_r=get_next_row(h_r,get);
  n_c=get_next_col(h_c,get);
  char body=get_board_at(game,n_r,n_c);
  char new_tail=body_to_tail(body);

  set_board_at(game,n_r,n_c,new_tail);
  set_board_at(game, h_r, h_c, ' ');


  game->snakes[snum].tail_row=n_r;
  game->snakes[snum].tail_col=n_c;

  return;

}

/* Task 4.5 */
void update_game(game_t *game, int (*add_food)(game_t *game)) {
  // TODO: Implement this function.
  unsigned int h_r,h_c,n_hr,n_hc;
  for(unsigned int i=0;i<game->num_snakes;i++){
    if(!game->snakes[i].live){
      continue;
    }
    h_r=game->snakes[i].head_row;
    h_c=game->snakes[i].head_col;
    char h=get_board_at(game,h_r,h_c);
    n_hr=get_next_row(h_r,h);
    n_hc=get_next_col(h_c,h);

    char next=get_board_at(game,n_hr,n_hc);
    if(next=='#'||is_snake(next)){
      set_board_at(game,h_r,h_c,'x');
      game->snakes[i].live=false;
      continue;
    }

    else if(next=='*'){
      update_head(game,i);
      add_food(game);
      continue;
    }
    else{
      update_head(game,i);
      update_tail(game,i);
    }


  }
  return;
}

/* Task 5.1 */
char *read_line(FILE *fp) {
  // TODO: Implement this function.
  bool line=false;
  size_t sz=10;
  size_t len=0;
  char * buf=malloc(sizeof(char)*sz);
  while(!line){
    char* result=fgets(buf+len,sz-len,fp);
    if(!result){
      if(len==0){
        free(buf);
        return NULL;
      }
      else{
        break;
      }
    }
    len+=strlen(buf+len);
    if(strchr(buf,'\n')==NULL){
      sz*=2;
      buf=realloc(buf,sizeof(char)*sz);
    }
    else{
      line=true;
    }
  }

  char *shrunk = realloc(buf, sizeof(char) * (len + 1));
  if (shrunk != NULL) {
    buf = shrunk;
  }
  return buf;
}

/* Task 5.2 */
game_t *load_board(FILE *fp) {
  // TODO: Implement this function.
  size_t sz=10;
  game_t* game=malloc(sizeof(game_t));
  game->board=malloc(sizeof(char*)*sz);
  unsigned int row=0;
  while(true){
    char* r=read_line(fp);
    if(r==NULL){
      break;
    }
    if(row==sz-1){
      sz*=2;
      char** new_board=realloc(game->board,sizeof(char*)*sz);
      if(new_board==NULL){
          return NULL;
      }
      game->board=new_board;
    }
    game->board[row]=r;
    row++;
  }
  game->board=realloc(game->board,sizeof(char*)*row);
  game->num_rows=row;
  game->snakes=NULL;
  game->num_snakes=0;
  return game;
}

/*
  Task 6.1

  Helper function for initialize_snakes.
  Given a snake struct with the tail row and col filled in,
  trace through the board to find the head row and col, and
  fill in the head row and col in the struct.
*/
static void find_head(game_t *game, unsigned int snum) {
  // TODO: Implement this function.
  int r=game->snakes[snum].tail_row;
  int c=game->snakes[snum].tail_col;
  char t=get_board_at(game,r,c);
  while(!is_head(t)){
    r=get_next_row(r,t);
    c=get_next_col(c,t);
    t=get_board_at(game,r,c);
  }
  game->snakes[snum].head_row=r;
  game->snakes[snum].head_col=c; 
}

/* Task 6.2 */
game_t *initialize_snakes(game_t *game) {
  // TODO: Implement this function.
  int count=0;
  int sz=1;
  game->snakes=malloc(sizeof(snake_t));
  for(unsigned  i=0;i<game->num_rows;i++){
    for(unsigned int j=0;j<strlen(game->board[i]);j++){
      if(is_tail(game->board[i][j])){
        snake_t s;
        s.tail_row=i;
        s.tail_col=j;
        s.live=true;
        if(count>=sz){
          sz*=2;
          snake_t* new_s=realloc(game->snakes,sizeof(snake_t)*sz);
          game->snakes=new_s;
        }
        game->snakes[count]=s;
        count++;
      }
    }
  }
  if(count==0){
    free(game->snakes);
    game->snakes=NULL;
  }
  else{
    game->snakes = realloc(game->snakes, sizeof(snake_t) * (size_t)count);
  }
  for(int i=0;i<count;i++){
    find_head(game,i);
  }
  
  game->num_snakes=(unsigned int)count;
  return game;
}
