#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

typedef enum { FALSE, TRUE } bool;

typedef struct player {
    char* name;
    int timer;  
} Player;

typedef enum {

    A, B, C,

    map_qtt
} map_select;

typedef struct coordinates {
    int x, y;
} Coordinates;

typedef struct dimensions {
    int width, height;
} Dimensions;

typedef enum {
    BOMB, POTION, KEY, NONE
} object_type, weapon_type;

typedef struct object {
    object_type type;
    int stats;
} Object;

typedef enum {
    EMPTY = ' ',
    CHEST = '?',
    WALL = '=',

    HERO = 'k',

    LOCK = '!',
    EXIT = '@'
} block_type;

typedef struct block {
    block_type type;
    Object object;
} Block;

typedef struct map {
    Dimensions dimensions;
    char** graphical;
    Block** functional;
    Coordinates exit;
} Map;

typedef struct POCHETE {
    Object * potions;
    Object * keys;
} Bag;

typedef struct hero {
    int health;
    Bag* magical_waist_bag;
    Coordinates position;
    Coordinates* trajectory;
    bool found_exit;
} Hero;

typedef enum {

    MOVE = 'W',
    REWIND = 'R',
    USE_KEY = 'K',
    OPEN_CHEST = 'E',
    
} hero_action;

//UTILS

//helper function to clear the input stream after read character(s)
void Clear_Input_Stream() {
    int c;
    //d==card characters until newline or end-of-file
    do { c = getchar(); }
    while ( c != '\n' && c != EOF );
}

void Gui_Clear(){

    system("clear");
    
}

//helper function to count how many occurrences of a character appear in a string
int strcnt(char* str, char to_count){

    int count = 0;
    
    for (int i = 0; i < strlen(str) && str[i] != '\0'; i++)
    { if (str[i] == to_count) { count++; } }

    return count;
}

//ENDOF UTILS

//////////////////////////////////////////////////////////////////////////////////////////

int Hero_Get_Health(Hero* hero){
    return hero->health;
}

//////////////////////////////////////////////////////////////////////////////////////////

//PLAYER


Player* Player_Alloc(){

    Player* new = (Player*)malloc(sizeof(Player));
    new->name = (char*)malloc(sizeof(char)*11);
    new->timer = 0;

    return new;

}

void Player_Set_Name(Player* player, char* name)
{ strcpy(player->name, name); }

//ENDOF PLAYER

//////////////////////////////////////////////////////////////////////////////////////////

//OBJECT

Object Object_Alloc(){
    Object new = (Object){NONE, 0};
    return new;
};

void Object_Set_Type(Object* object, object_type type)
{ object->type = type; };
void Object_Set_Stats(Object* object, int stats)
{ object->stats = stats; };

int Object_Get_Stats(Object object){
    return object.stats;
}
object_type Object_Get_Type(Object object){
    return object.type;
};

//ENDOF OBJECT

//////////////////////////////////////////////////////////////////////////////////////////

//BLOCK


void Block_Set_Type(Block* block, block_type type){
    block->type = type;
}
void Block_Set_Object(Block* block, Object object){
    block->object = object; 
}

block_type Block_Get_Type(Block* block)
{ return block->type; };
Object Block_Get_Object(Block* block){
    return block->object;
}

Block** Block_Matrix_Alloc(int height, int width){

    Block** block_matrix = (Block**)(malloc(sizeof(Block*)*height));

    for (int i = 0; i < height; i++){
        block_matrix[i] = (Block*)malloc(sizeof(Block)*width);
    }

    return block_matrix;

}

//ENDOF BLOCK

//////////////////////////////////////////////////////////////////////////////////////////


//MAP

Map* Map_Alloc(){ 
    
    Map* new = (Map*)malloc(sizeof(Map));

    return new;

}

//--helper functions for the loaders--

int Map_Count_Chest(Map* map){

    int chest_count = 0;
    for (int i = 0; i<map->dimensions.height; i++){
        
        chest_count += strcnt(map->graphical[i], '?');

    }

    return chest_count;

}

int Map_Count_Locked_Doors(Map* map){

    int locked_door_count = 0;
    for (int i = 0; i<map->dimensions.height; i++){
        
        locked_door_count += strcnt(map->graphical[i], '!');

    }

    return locked_door_count;

}

object_type* Generate_Rand_Chest_Objects_Arr(int chest_count, int locked_door_count){

    object_type* objects_arr = (object_type*)malloc(sizeof(object_type)* chest_count);
    object_type aux[chest_count];

    for (int i = 0; i<locked_door_count; i++){
        aux[i] = KEY;
    }

    for (int i = locked_door_count; i<chest_count; i++){
        
        int rand_select = rand() % 2;
        
        if (rand_select == 1) { aux[i] = POTION; }
        if (rand_select == 0) { aux[i] = BOMB; }

    }

    int chest_count_aux = chest_count;

    for (int i = 0; i < chest_count; i++){

        int rand_index = rand() % chest_count_aux;
        
        objects_arr[i] = aux[rand_index];

        aux[rand_index] = aux[chest_count_aux-1];

        chest_count_aux--;
    }

    return objects_arr;
}
//--end of helper functions for the loaders--

void Map_Load_Dimensions(Map* map, map_select selected_map){
    
    FILE* f_map;

    if(selected_map == A)
    { f_map = fopen("map_a.txt", "r"); }
    if(selected_map == B)
    { f_map = fopen("map_b.txt", "r"); }
    if(selected_map == C)
    { f_map = fopen("map_c.txt", "r"); }
      
    int width = 0, height = 0;

    char buff[1024];

    fgets(buff, sizeof(buff), f_map);
    width = strlen(buff);

    fseek(f_map, 0, SEEK_SET);

    while(fgets(buff, sizeof(buff), f_map))
    { height++; }

    fclose(f_map);

    map->dimensions.width = width;
    map->dimensions.height = height;

}

void Map_Load_Graphical(Map* map, map_select game_map){

    map->graphical = (char**)malloc(sizeof(char*)* (map->dimensions.height));

    for (int i = 0; i < map->dimensions.height; i++){
        map->graphical[i] = (char*)malloc(sizeof(char) * (map->dimensions.width));
    }

    FILE* f_map;

    if(game_map == A)
    { f_map = fopen("map_a.txt", "r"); }
    if(game_map == B)
    { f_map = fopen("map_b.txt", "r"); }
    if(game_map == C)
    { f_map = fopen("map_c.txt", "r"); }

    for (int i = 0; i < map->dimensions.height; i++){

        fgets(map->graphical[i], map->dimensions.width + 1, f_map);

        char* check_new_line = strchr(map->graphical[i], '\n');

        if(check_new_line != NULL){ *check_new_line = '\0';}
        
    }
    
    fclose(f_map);

}

void Map_Load_Functional(Map* map, Hero* hero){

    int chest_count = Map_Count_Chest(map);
    int locked_door_count = Map_Count_Locked_Doors(map);
    //hero->keys_qtt = locked_door_count; //gambiarra, talvez não precise
    object_type* objects_arr = Generate_Rand_Chest_Objects_Arr(chest_count, locked_door_count);

    map->functional = Block_Matrix_Alloc(map->dimensions.height, map->dimensions.width);

    for (int i = 0; i < map->dimensions.height; i++){
        for (int j = 0; j < map->dimensions.width; j++){

            switch (map->graphical[i][j]) {

            case EMPTY:
                map->functional[i][j].type = EMPTY;
                map->functional[i][j].object = (Object){NONE, 0};
                break;

            case CHEST:
                map->functional[i][j].type = CHEST;
                map->functional[i][j].object = (Object){NONE, 0};
                Object_Set_Type(&(map->functional[i][j].object), objects_arr[chest_count-1]);

                switch (map->functional[i][j].object.type) {
                    case BOMB:
                        int rand_stats_bomb = -(1 + (rand()%4)); //random value from -1 to -4
                        Object_Set_Stats(&(map->functional[i][j].object), rand_stats_bomb);
                        break;

                    case POTION:
                        int rand_stats_potion = 1 + (rand()%5); //random value from 1 to 5
                        Object_Set_Stats(&(map->functional[i][j].object), rand_stats_potion);
                        break;

                    case KEY:
                        Object_Set_Stats(&(map->functional[i][j].object), 0);
                        break;

                    default:
                        break;
                }

                chest_count--;

                break;

            case WALL:
                map->functional[i][j].type = WALL;
                map->functional[i][j].object = (Object){NONE,0};
                break;

            case HERO:
                map->graphical[i][j] = HERO;
                Coordinates hero_position = {j, i};
                Coordinates* trajectory = (Coordinates*)malloc(sizeof(Coordinates)*2);
                trajectory[0] = hero_position;
                trajectory[1] = (Coordinates){-1,-1};
                hero->position = hero_position;
                hero->trajectory = trajectory;
                break;

            case LOCK:
                map->functional[i][j].type = LOCK;
                map->functional[i][j].object = (Object){NONE,0};
                break;

            case EXIT:
                map->functional[i][j].type = EXIT;
                map->functional[i][j].object = (Object){NONE,0};                
                break;

            default:
                break;
            }
        }
    }

    free(objects_arr);

}

void Map_Load(Map* map, map_select selected_map, Hero* hero){

    Map_Load_Dimensions(map, selected_map);
    Map_Load_Graphical(map, selected_map);
    Map_Load_Functional(map, hero);

}

Block* Map_Get_Block(Map* map, int x, int y)
{ return &(map->functional[y][x]); }

void Map_Print(Map* map){

    for (int collumn_id = '!'; collumn_id < map->dimensions.width + '!' - 1; collumn_id++){
        if (collumn_id == '!'){
            printf("   %c", collumn_id);
        }
        else if (collumn_id == map->dimensions.width + '!' - 2){
            printf(" %c\n", collumn_id);
        }
        else {
            printf(" %c", collumn_id);
        }
    }

    for (int i = 0; i<map->dimensions.height; i++) {
        for(int j = 0; j<map->dimensions.width; j++) {
            if (j==0){
                printf(" %c %c", i+'!', map->graphical[i][j]);
            }
            else if (j<map->dimensions.width - 2){
                if (i != 0 && i != map->dimensions.height -1 && map->graphical[i][j] == '='){
                    if (map->graphical[i-1][j] == '=' && map->graphical[i+1][j] == '='){
                        if ( map->graphical[i][j-1] == '=')
                        { printf("-%c", '|'); }
                        else { printf(" %c", '|'); }
                    }
                    else if ( map->graphical[i][j-1] == '=')
                    { printf("-%c", '-'); }
                    else
                    { printf(" %c", '-'); }
                } else {  printf(" %c",  map->graphical[i][j]);}
            }
            else if (j==map->dimensions.width - 2){
                printf(" %c %c", map->graphical[i][j], i+'!');
            }
            else if (j==map->dimensions.width - 1){
                printf(" %c\n", map->graphical[i][j]);
            }
        }
    }
    for (int collumn_id = '!'; collumn_id < map->dimensions.width + '!' - 1; collumn_id++){
        if (collumn_id == '!'){
            printf("   %c", collumn_id);
        }
        else if (collumn_id == map->dimensions.width + '!' - 2){
            printf(" %c\n", collumn_id);
        }
        else {
            printf(" %c", collumn_id);
        }
    }

    printf("\n");

}

bool Hero_Passed_Through(Hero* hero, Coordinates to_eval){

    for (
        int i = 0;
        hero->trajectory[i].x != -1 && hero->trajectory[i].y != -1;
        i++
    ){
        if(
            hero->trajectory[i].x == to_eval.x
            && 
            hero->trajectory[i].y == to_eval.y
        ){

            return TRUE;

        }
    }    

    return FALSE;

}

void Map_Update_Graphical(Map* map, Hero* hero){

    for (int i=0; i<map->dimensions.height; i++){
        for (int j=0; j<map->dimensions.width; j++){

            if (i == hero->position.y && j == hero->position.x){
                map->graphical[i][j] = 'k';
            }

            else {

                switch (map->functional[i][j].type) {

                case EMPTY:
                    Coordinates to_eval = {j,i};
                    if(Hero_Passed_Through(hero, to_eval))
                    { map->graphical[i][j] = '.'; }
                    else { map->graphical[i][j] = ' '; }

                    break;

                case CHEST:
                    if (map->functional[i][j].object.type == NONE) {
                        map->functional[i][j].type = EMPTY;
                        map->graphical[i][j] = ' ';
                    }
                    else { map->graphical[i][j] = '?'; }
                    break;

                case WALL:
                    map->graphical[i][j] = '=';
                    break;

                case LOCK:
                    map->graphical[i][j] = '!';
                    break;
                    //GOTTA FIGURE OUT THE MECHANICS OF THIS

                case EXIT:
                    map->graphical[i][j] = '@';
                    break;

                default:
                    break;
                }
            }
        }
    }

    for (
        int i = 0;
        hero->trajectory[i].x != -1 && hero->trajectory[i].y != -1;
        i++
    ){
        if (hero->trajectory[i].x != hero->position.x && hero->trajectory[i].y != hero->position.y)
        map->graphical[hero->trajectory[i].y][hero->trajectory[i].x] = '.';
    }    

}

//ENDOF MAP

//////////////////////////////////////////////////////////////////////////////////////////

Bag* Bag_Alloc(){

    Bag* new = (Bag*)malloc(sizeof(Bag));

    new->potions = (Object*)malloc(sizeof(Object)*10);
    for (int i=0; i<10; i++) { new->potions[i] = (Object){NONE,0}; }

    new->keys = (Object*)malloc(sizeof(Object)*5);
    for (int i=0; i<5; i++){ new->keys[i] = (Object){NONE,0}; }
    
    return new;
}

Hero* Hero_Alloc(){

    Hero* new = (Hero*)malloc(sizeof(Hero));
    new->magical_waist_bag = Bag_Alloc();
    new->health = 10;
    new->trajectory = NULL;
    //hero->position == set by Map_Load()

    return new;

};

//TRACKER

typedef struct {
    bool was_visited;
    int distance;
} Tracker;

Tracker** Tracker_Matrix_Alloc(Map* map){
    Tracker** map_tracker = (Tracker**) malloc(sizeof(Tracker*) * map->dimensions.height);
    for (int i = 0; i < map->dimensions.height; i++){
        map_tracker[i] = (Tracker*) malloc(sizeof(Tracker) * map->dimensions.width);
    }

    return map_tracker;
}

void Tracker_Matrix_Update(Tracker** map_tracker, Coordinates to_update, int distance){
    map_tracker[to_update.y][to_update.x].was_visited = TRUE;
    map_tracker[to_update.y][to_update.x].distance = distance;
}
//ENQUEUED

typedef struct Enqueued {
    Coordinates this;
    struct Enqueued* after;
} Enqueued;

Enqueued * Enqueued_Alloc(){
    Enqueued* new = (Enqueued*)malloc(sizeof(Enqueued));
}

void Enqueued_Set_After(Enqueued* e, Enqueued* after){
    e->after = after;
}

void Enqueued_Set_Coordinates(Enqueued* e, Coordinates coordinates){
    e->this = coordinates;
}

//QUEUE

typedef struct queue {
    Enqueued* first;
    Enqueued* last;
} Queue;

Queue * Queue_Alloc(){
    Queue* q = (Queue*)malloc(sizeof(Queue));
    q->first = NULL;
    q->last = NULL;
    return q;
}

void Queue_Enqueue(Queue* q, Coordinates to_enqueue){

    Enqueued* e = Enqueued_Alloc();
    Enqueued_Set_After(e, NULL);
    Enqueued_Set_Coordinates(e, to_enqueue);

    if (q->first == NULL){
        q->first = e;
        q->last = e;
    }
    else {
        q->last->after = e;
        q->last = e;
    }

}

Coordinates Queue_Dequeue(Queue* q){

    if (q->first == NULL){
        Coordinates none;
        none.x=-1;
        none.y=-1;
        return none;
    }
    else {
        Enqueued* to_free = q->first;
        Coordinates to_return = to_free->this;
        q->first = q->first->after;
        free(to_free);
        return to_return;
    }

}

bool is_reachable(Coordinates to_eval, Map* map, Tracker** map_tracker) {
    // Check bounds
    if (
        to_eval.x < 0 || to_eval.x >= map->dimensions.width
        ||
        to_eval.y < 0 || to_eval.y >= map->dimensions.height
    ) {
        return FALSE;
    }
    
    // Check if already visited
    if (map_tracker[to_eval.y][to_eval.x].was_visited) {
        return FALSE;
    }
    
    // Check if cell is accessible
    switch (map->graphical[to_eval.y][to_eval.x]) {
        case '!': case '=': case '?':
        return FALSE;
    }
    
    return TRUE;
}

Coordinates * Hero_Copy_Trajectory(Coordinates * original){

    int size = 0;
    for (; original[size].x != -1 && original[size].y != -1; size++);

    size++;

    Coordinates* copy = (Coordinates*)malloc(sizeof(Coordinates)*size);

    for (int i=0; i<size; i++){
        copy[i] = original[i];
    }

    return copy;

}

Bag* Hero_Copy_Bag(Bag* original){

    Bag* copy = Bag_Alloc();

    for (int i = 0; i<5; i++){
        copy->keys[i] = original->keys[i];
    }

    for (int i = 0; i<10; i++){
        copy->potions[i] = original->potions[i];
    }

    return copy;
}

Hero* Hero_Copy(Hero* original){
    
    Hero* copy = Hero_Alloc();

    copy->health = original->health;
    copy->found_exit = original->found_exit;
    copy->position = original->position;

    copy->trajectory = Hero_Copy_Trajectory(original->trajectory);
    copy->magical_waist_bag = Hero_Copy_Bag(original->magical_waist_bag);

    return copy;

}

char** Map_Copy_Graphical(char** original, int height, int width){

    char** copy = (char**)malloc(sizeof(char*)*height);
    for (int i = 0; i < height; i++){
        copy[i] = (char*)malloc(sizeof(char)*width);
        for (int j = 0; j<width; j++){
            copy[i][j] = original[i][j];
        }
    }

    return copy;

}

Block** Map_Copy_Functional(Block** original, int height, int width){

    Block** copy = (Block**)malloc(sizeof(Block*)*height);
    for (int i = 0; i < height; i++){
        copy[i] = (Block*)malloc(sizeof(Block)*width);
        for (int j = 0; j<width; j++){
            copy[i][j].object = original[i][j].object;
            copy[i][j].type = original[i][j].type;
        }
    }

    return copy;

}

Map* Map_Copy(Map* original){

    Map* copy = Map_Alloc();

    copy->dimensions = original->dimensions;
    copy->exit = original->exit;
    copy->graphical = Map_Copy_Graphical(original->graphical, original->dimensions.height, original->dimensions.width);
    copy->functional = Map_Copy_Functional(original->functional, original->dimensions.height, original->dimensions.width);

    return copy;

}

typedef struct gamestate {
    Map *map_state;
    Hero *hero_state;
    struct gamestate* prev;
    int states_before;
} GameState;

void GameState_Save_Hero(GameState** game_state, Hero* hero){
    (*game_state)->hero_state = hero;
}

void GameState_Save_Map(GameState** game_state, Map* map){
    (*game_state)->map_state = map;
};

void GameState_Save(GameState* *current_game_state, Hero* hero, Map* map){

    GameState* new_game_state = (GameState*)malloc(sizeof(GameState));
    new_game_state->prev = *current_game_state;
    GameState_Save_Hero(&new_game_state, hero);
    GameState_Save_Map(&new_game_state, map);

    *current_game_state = new_game_state;

    if ((*current_game_state)->prev == NULL)
    { (*current_game_state)->states_before = 0; }
    else
    { (*current_game_state)->states_before = (*current_game_state)->prev->states_before + 1; }

    
};

void GameState_Set_Hero(GameState** game_state, Hero** hero){

    //free((*hero)->trajectory);

    free((*hero)->magical_waist_bag->keys);
    free((*hero)->magical_waist_bag->potions);
    free((*hero)->magical_waist_bag);

    free((*hero));

    (*hero) = (*game_state)->hero_state;

}

void GameState_Set_Map(GameState** game_state, Map** map){
    
    for (int i = 0; i<(*map)->dimensions.height; i++)
    {free((*map)->graphical[i]);}
    free((*map)->graphical);

    for (int i = 0; i<(*map)->dimensions.height; i++)
    {free((*map)->functional[i]);}
    free((*map)->functional);

    free((*map));

    (*map) = (*game_state)->map_state;

}

void GameState_Set_Prev(GameState** prev_gamestate, Hero** hero, Map** map){

    GameState_Set_Hero(prev_gamestate, hero);
    GameState_Set_Map(prev_gamestate, map);

    *prev_gamestate = (*prev_gamestate)->prev;

}

bool Hero_Move(Hero* hero, Map* map, Coordinates destination){

    //get current position
    //check if next position == valid
    //move if it ==
    //do nothing if it !=

    block_type destination_block_type = Block_Get_Type(Map_Get_Block(map, destination.x, destination.y));
    
    if (destination_block_type != WALL && destination_block_type != CHEST && destination_block_type != LOCK) {
        
        Tracker** map_tracker = Tracker_Matrix_Alloc(map);
        Queue* q = Queue_Alloc();
        Coordinates parent_of[map->dimensions.height][map->dimensions.width];
        //this will be used as a traceback

        Queue_Enqueue(q, hero->position);
        
        Tracker_Matrix_Update(map_tracker, hero->position, 0);
        
        bool accessible = FALSE;

        Coordinates current;

        do {
            
            current = Queue_Dequeue(q);

            if (current.x == destination.x && current.y == destination.y) {
                accessible = TRUE;
                break;
            }

            //right, down, left, up
            int x_vary[] = {1, 0, -1, 0};
            int y_vary[] = {0, 1, 0, -1};

            // to go through all 4 directions
            for (int i = 0; i < 4; i++) {

                Coordinates to_eval;

                to_eval.x = current.x + x_vary[i];
                to_eval.y = current.y + y_vary[i];
                
                if (is_reachable(to_eval, map, map_tracker)) {

                    int to_eval_distance = map_tracker[current.y][current.x].distance + 1;

                    Tracker_Matrix_Update(map_tracker, to_eval, to_eval_distance);
                    
                    parent_of[to_eval.y][to_eval.x] = current;
                    
                    Queue_Enqueue(q, to_eval);
                }
            }

        } while (q->first != NULL);
        //if first in queue is null, then no one is in queue; search wasn't successful i.e. position not reachable       

        if (accessible){

            int coordinates_passed_through = map_tracker[destination.y][destination.x].distance + 1;
            //distance + the initial block

            Coordinates* trajectory = (Coordinates*)malloc(sizeof(Coordinates) * coordinates_passed_through + 1);
            //1 extra as a terminator

            for (int i = coordinates_passed_through-1; i >= 0; i--){
                trajectory[i] = current;
                current = parent_of[current.y][current.x];
            }

            trajectory[coordinates_passed_through] = (Coordinates){-1,-1};
            //terminator

            hero->trajectory = trajectory;
            hero->position = destination;

            bool to_return = TRUE;
        }

        else { return FALSE; }

    }

    else { return FALSE; }

    if (Block_Get_Type(&(map->functional[hero->position.y][hero->position.x])) == EXIT){ 

        hero->found_exit = TRUE;

    }

    return TRUE;

}

bool Hero_Use_Key(Hero* hero){
    bool has_key = FALSE;
    for (int i = 0; i<5; i++){
        if (hero->magical_waist_bag->keys[i].type != NONE) { 
            hero->magical_waist_bag->keys[i] = (Object){NONE,0};
            has_key = TRUE;
            break;
        } 
    }

    return has_key;

}

bool Hero_Unlock(Hero* hero, Map* map){

    int c=0;
    int i=0, j=1;

    while(c<4){

        Block* block_to_check = Map_Get_Block(map, hero->position.x + j, hero->position.y + i);

        if ( Block_Get_Type(block_to_check) == LOCK ) {
            if (Hero_Use_Key(hero)){
                Block_Set_Type(block_to_check, EMPTY);
                Block_Set_Object(block_to_check, (Object){NONE,0});
                return TRUE;
            }
        }

        i*=(-1); j*=(-1);

        if (c==1){ i=1; j=0; }
        //these rotate the coordinates of the block that is being verified

        c++;

    }

    return FALSE;
};

bool Hero_Open_Chest(Hero* hero, Map* map){

    //right, down, left, up
    int x_vary[] = {1, 0, -1, 0};
    int y_vary[] = {0, 1, 0, -1};

    for (int i = 0; i<4; i++){
        if (
            Block_Get_Type(
                Map_Get_Block(map, hero->position.x + x_vary[i], hero->position.y + y_vary[i])
            ) == CHEST
            &&
            Block_Get_Object(
                Map_Get_Block(map, hero->position.x + x_vary[i], hero->position.y + y_vary[i])
            ).type != NONE
        ){

            Object inside_chest = Block_Get_Object(Map_Get_Block(map, hero->position.x + x_vary[i], hero->position.y + y_vary[i]));

            switch(Object_Get_Type(inside_chest)){

                case BOMB:
                    hero->health += Object_Get_Stats(inside_chest);
                    break;

                case POTION:
                    for (int i = 0; i<10; i++){
                        if (hero->magical_waist_bag->potions[i].type == NONE)
                        { hero->magical_waist_bag->potions[i] = inside_chest; break; }
                    }
                    break;
                
                case KEY:
                    for (int i = 0; i<5; i++){
                        if (hero->magical_waist_bag->potions[i].type == NONE)
                        { hero->magical_waist_bag->keys[i] = inside_chest; break; }
                    }
                    break;
            }

            Block_Set_Object(Map_Get_Block(map, hero->position.x + x_vary[i], hero->position.y + y_vary[i]), (Object){NONE,0});

            return TRUE;
        }
    }

    return FALSE;
}

bool Hero_Drink_Potion(Hero* hero, hero_action current_action){

    if (hero->magical_waist_bag->potions[current_action-'0'-1].type != NONE){
        
        hero->health += Object_Get_Stats(
            hero
            ->magical_waist_bag
            ->potions[current_action-'0'-1]
        );

        hero->magical_waist_bag->potions[current_action-'0'-1] = (Object){NONE,0};

        return TRUE;

    }

    else { return FALSE; }
}

bool Hero_Found_Exit(Hero* hero){
    return hero->found_exit;
};

void Hero_Print(Hero* hero){

    int health;
    health = hero->health;

    printf("HEALTH: %d/10\n\n", health);

    Object * potions;
    potions = hero->magical_waist_bag->potions;

    printf("POTIONS:\n");
    for (int i = 0; i<10; i++){

        if (potions[i].type != NONE){
            
            switch (Object_Get_Stats(potions[i])) {
            case 1:
                printf("|F|");
                break;
            case 2:
                printf("|D|");
                break;
            case 3:
                printf("|C|");
                break;
            case 4:
                printf("|B|");
                break;
            case 5:
                printf("|A|");
                break;
            
            default:
                break;
            }

        } else { printf("| |"); }

    } printf("\n");

    for (int i = 0; i < 10; i++){
        if (i+1 == 10) { printf(" 0 "); } 
        else { printf(" %d ", i+1); }
    }
    //para numerar os slots

    printf("\n\n");

    Object * keys = hero->magical_waist_bag->keys;
    int c = 0;
    while (keys[c].type != NONE && c < 5)
    {c++;};

    printf("KEYS: "); for(int i = 0; i < c; i++){ printf("#"); }

    printf("\n\n");
    
}

//ENDOF HERO

//////////////////////////////////////////////////////////////////////////////////////////

//TURN

bool New_Turn(Hero** hero, Map** map, GameState** game_state) {

    bool failure = FALSE;

    Map_Print((*game_state)->map_state);
    Hero_Print((*game_state)->hero_state);

    printf("REWINDS LEFT: %d", (*game_state)->states_before);

    printf("\n\n>>");

    hero_action current_action = fgetc(stdin); Clear_Input_Stream();

    switch (current_action){

        case MOVE:

            printf("ROW>> ");
            char y = fgetc(stdin); Clear_Input_Stream();
            printf("COLLUMN>> ");
            char x = fgetc(stdin); Clear_Input_Stream();

            if (
                y >= '!' && y <= '!' + (*map)->dimensions.height - 1
                &&
                x >= '!' && x <= '!' + (*map)->dimensions.width - 1
            ) {
                Coordinates selected_destination = {x - '!', y - '!'};
                if (Hero_Move(*hero, *map, selected_destination))
                { GameState_Save(game_state, *hero, *map); }
            } break;
        
        case USE_KEY:
            if (Hero_Unlock(*hero, *map))
            { GameState_Save(game_state, *hero, *map); }
            break;

        case OPEN_CHEST:
            if (Hero_Open_Chest(*hero, *map))
            { GameState_Save(game_state, *hero, *map); }
            break;
        
        case REWIND:
            if ((*game_state)->states_before > 0)
            { GameState_Set_Prev(game_state, hero, map); }
            break;

        default:
            if(current_action >= '0' && current_action <= '9') {
                if (Hero_Drink_Potion(*hero, current_action))
                { GameState_Save(game_state, *hero, *map); }
            } break;
    }

    Map_Update_Graphical(*map, *hero);

    Gui_Clear();

    if (Hero_Get_Health(*hero) <= 0) { failure = TRUE; }

    return failure;

}

//ENDOF TURN

//////////////////////////////////////////////////////////////////////////////////////////

int main() {

    srand(time(NULL));

    char start_or_quit;

    do {

        printf("\n\nELEMOCKED 2\n\n[S] Start [Q] Quit\n\n>>");
        start_or_quit = fgetc(stdin); Clear_Input_Stream();
        Gui_Clear();

    } while (start_or_quit != 'S' && start_or_quit != 'Q');

    while (start_or_quit == 'S'){

        Player* player = Player_Alloc();

        char name[11];
        printf("NAME (max 10 chars.):\n\n>>");
        fgets(name, 10, stdin); Clear_Input_Stream(); Gui_Clear();
        name[10] = '\0';

        Player_Set_Name(player, name);

        map_select selected_map; do {

            printf("Select Map ([A], [B], [C]):\n\n>>");
            selected_map = fgetc(stdin); Clear_Input_Stream(); Gui_Clear();

            if(selected_map == 'A' || selected_map == 'B' || selected_map == 'C') { selected_map-='A'; }

        } while (selected_map != A && selected_map != B && selected_map != C);
        
        Map* map = Map_Alloc();
        Hero* hero = Hero_Alloc();
        GameState* current_game_state = NULL;

        Map_Load(map, selected_map, hero);

        GameState_Save(&current_game_state, hero, map);

        bool failed = FALSE;
        bool won = FALSE;

        //START TIMER HERE
        //int timer = 0;
        //Player_Set_Timer(player, timer);

        do {
            Hero* copy_of_hero = Hero_Copy(hero);
            Map* copy_of_map = Map_Copy(map);
            failed = New_Turn(&copy_of_hero, &copy_of_map, &current_game_state);
            won = Hero_Found_Exit(copy_of_hero);
            hero = copy_of_hero;
            map = copy_of_map;
        }
        while ( 
            ( ! failed )
            &&
            ( ! won )
        );

        do {
            
            if (failed){
                printf("\n\nYOU FAILED!");
            }

            if (won){
                printf("\n\nYOU WIN!");
            }

            printf("\n\nPLAY AGAIN?\n\n[S] YES [Q] NO\n\n>>");
            start_or_quit = fgetc(stdin); Clear_Input_Stream();
            Gui_Clear();

        } while (start_or_quit != 'S' && start_or_quit != 'Q');
    }
}