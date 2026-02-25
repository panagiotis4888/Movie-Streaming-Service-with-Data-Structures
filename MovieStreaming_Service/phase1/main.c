/*
 * ============================================
 * file: main.c
 * @Author John Malliotakis (jmal@csd.uoc.gr)
 * @Version 23/10/2023
 *
 * @e-mail hy240@csd.uoc.gr
 *
 * @brief Main function
 *        for CS240 Project Phase 1,
 *        Winter Semester 2023-2024
 * @see   Compile using supplied Makefile by running: make
 * ============================================
 */
#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>

#include "streaming_service.h"

/* Maximum input line size */
#define MAX_LINE 1024

/* 
 * Uncomment the following line to
 * enable debugging prints
 * or comment to disable it
 */
/* #define DEBUG */
#ifdef DEBUG
#define DPRINT(...) fprintf(stderr, __VA_ARGS__);
#else
#define DPRINT(...)
#endif /* DEBUG */

struct user * head_of_users;

struct user * guard;

struct user * helper, *phelper;

struct new_movie * head_of_new_movies;
struct movie * array_of_movies[6];



void init_structures(void)
{
	guard = malloc(sizeof(struct user));
	guard->uid = -1;


	head_of_users = guard;

	head_of_new_movies = NULL;
	int i;	
	for( i=0;i<6;i++){
		array_of_movies[i]=NULL;
	}

}

void destroy_structures(void)
{
	/*
	 * TODO: For a bonus
	 * empty all lists and stacks
	 * and free all memory associated
	 * with list/stack nodes here
	 */
}


/*
 * Register User - Event R
 * 
 * Adds user with ID uid to
 * users list, as long as no
 * other user with the same uid
 * already exists.
 *
 * Returns 0 on success, -1 on
 * failure (user ID already exists,
 * malloc or other error)
 */
int register_user(int uid){
	helper = head_of_users;

	while(helper!=guard && helper->uid!=uid){
		helper = helper->next;
	}

	if(helper == guard){/*den vrethike to stoixeio*/
		struct user * P;
		P = malloc(sizeof(struct user));
		P->uid = uid;

		P->suggestedHead = P->suggestedTail = NULL;
		P->watchHistory = NULL;
		
		P->next = head_of_users;
		head_of_users = P;

		return 0;
	}

	return 1;
}

void print_users_R(int uid, int done){
	printf("R %d\nUsers = ", uid);
	helper = head_of_users;
	while(helper!=guard){
		printf("%d, ",helper->uid);
		helper=helper->next;

	}

	if(done==0){
		printf("\nDONE");
	}else{
		printf("\nFAILED");
	}

	printf("\n\n");

}
/*
 * Unregister User - Event U
 *
 * Removes user with ID uid from
 * users list, as long as such a
 * user exists, after clearing the
 * user's suggested movie list and
 * watch history stack
 */

int unregister_user(int uid){
	phelper = NULL;
	helper = head_of_users;
	while(helper!=guard&&helper->uid!=uid){
		phelper=helper;
		helper=helper->next;
	}

	if(helper!=guard){
		/*arxi tis listas*/
		if(helper==head_of_users){
			head_of_users=helper->next;
		}else{/*den eimai i arxi tis listas*/
			phelper->next=helper->next;
		}

		return 0;
	}

	return -1;
}

void print_users_U(int uid, int done){
	printf("U %d\nUsers = ", uid);
	helper = head_of_users;
	while(helper!=guard){
		printf("%d, ",helper->uid);
		helper=helper->next;

	}

	if(done==0){
		printf("\nDONE");
	}else{
		printf("\nFAILED");
	}

	printf("\n\n");

}




/*
 * Add new movie - Event A
 *
 * Adds movie with ID mid, category
 * category and release year year
 * to new movies list. The new movies
 * list must remain sorted (increasing
 * order based on movie ID) after every
 * insertion.
 *
 * Returns 0 on success, -1 on failure
 */
int add_new_movie(unsigned mid, movieCategory_t category, unsigned year){

	/*kanoume eisagwgi se taksinomimeni lista me vasi to mid
	 to head tis listas mas einai to head_of_new_movies
	     5->7->9->10->12;*/

	struct new_movie * helper_movies;
	struct new_movie * phelper_movies = NULL;
	helper_movies = head_of_new_movies;

	if(helper_movies==NULL){/*adeia lista*/

				struct new_movie * nea_tainia;
				nea_tainia = ( struct new_movie* ) malloc(sizeof(struct new_movie));
				nea_tainia->next = head_of_new_movies;
				nea_tainia->info.mid=mid;
				nea_tainia->info.year=year;
				nea_tainia->category=category;
				head_of_new_movies=nea_tainia;
				return 0;
	}

	while(helper_movies!=NULL){
		
		if(helper_movies==head_of_new_movies){
			/*mpainw stin arxi tis yparxousas*/
			if(mid<helper_movies->info.mid){

				struct new_movie * nea_tainia;
				nea_tainia = ( struct new_movie* ) malloc(sizeof(struct new_movie));
				nea_tainia->next = head_of_new_movies;
				nea_tainia->info.mid=mid;
				nea_tainia->info.year=year;
				nea_tainia->category=category;
				head_of_new_movies=nea_tainia;
				return 0;
			}
	  	}else{

			if(mid<helper_movies->info.mid){/*endiamesa*/

				struct new_movie * nea_tainia;
				nea_tainia = ( struct new_movie* ) malloc(sizeof(struct new_movie));
				
				nea_tainia->info.mid=mid;
				nea_tainia->info.year=year;
				nea_tainia->category=category;
				
				nea_tainia->next = phelper_movies->next;
				phelper_movies->next = nea_tainia;
				return 0;
			}
			

	  	}

		phelper_movies = helper_movies;
		helper_movies=helper_movies->next;
	}

	/*mpaineis sto telos*/

	struct new_movie * nea_tainia;
	nea_tainia = ( struct new_movie* ) malloc(sizeof(struct new_movie));
				
	nea_tainia->info.mid=mid;
	nea_tainia->info.year=year;
	nea_tainia->category=category;
				
	nea_tainia->next = NULL;
	phelper_movies->next = nea_tainia;
				

	return 0;

}
void print_newmovie(unsigned mid, movieCategory_t category, unsigned year,int done){
	struct new_movie * mhelper;
	mhelper = head_of_new_movies;
	
	printf("A %d %d %d\nNew movies =  ", mid,category,year);
	
	while(mhelper!=NULL){
		printf("%d %d %d, ",mhelper->info.mid, mhelper->category, mhelper->info.year);
		mhelper=mhelper->next;
	}

	if(done==0){
		printf("\nDONE");
	}else{
		printf("\nFAILED");
	}

	printf("\n\n");
}
/*
 * Distribute new movies - Event D
 *
 * Distributes movies from the new movies
 * list to the per-category sorted movie
 * lists of the category list array. The new
 * movies list should be empty after this
 * event. This event must be implemented in
 * O(n) time complexity, where n is the size
 * of the new movies list
 */
/*boithitiki sunartisi gia ta mallocs*/
struct movie * create_category(struct movie ** katigoria , unsigned mid, unsigned year,struct movie * last_katigoria){
	
	struct movie * p = (struct movie *)malloc (sizeof(struct movie));
	if(p==NULL){
		printf("apetuxe i desmeusi toy komboy!\n");
		return NULL;
	}
	if(*katigoria==NULL){
		p->next=NULL;
		p->info.mid = mid;
		p->info.year = year;
		*katigoria = p;

	}else{

		p->info.mid = mid;
		p->info.year = year;
		p->next = NULL;
		last_katigoria->next = p;

	}

	return p;

}
void print_movie(struct movie *head, int i){
	
	int counter = 0;
	if(i==0){
		printf("Horror: ");
	}else if(i==1)
	{
		printf("Sci-fi: ");
	}else if(i==2){
		printf("Drama: ");
	}else if(i==3){
		printf("Romance: ");
	}else if(i==4)
	{
		printf("Documentary: ");
	}else if(i==5){
		printf("Comedy: ");
	}

	struct movie *tmp=head;
	
	while(tmp!=NULL){
		 
		
		printf("%d %d, ",tmp->info.mid,counter);
		counter++;
	

		tmp=tmp->next;
	}
}

void delete(struct movie * L,struct movie * tmp){

	while(L!=NULL){
		tmp = L;
		L=L->next;
		free(tmp);
	}

}


void distribute_new_movies(void){
	struct new_movie * L = head_of_new_movies;
	struct movie * Horror = NULL;
	struct movie * Sci_fi = NULL;
	struct movie * Drama = NULL;
	struct movie * Romance = NULL;
	struct movie * Documentary = NULL;
	struct movie * Comedy = NULL;

	/*lista*/

	struct movie * H_front = NULL;
	struct movie * H_Back = NULL;
	struct movie * S_front =  NULL;
	struct movie * S_back = NULL;
	struct movie * D_front = NULL;
	struct movie * D_back = NULL;
	struct movie * R_front = NULL;
	struct movie * R_back = NULL;
	struct movie * Doc_front = NULL;
	struct movie * Doc_back = NULL;
	struct movie * C_back = NULL;
	
	/*boithitiki metabliti*/
	struct new_movie * tmp1 = L;
	struct new_movie * tmp2 = L;
	while(L!=NULL){
		struct new_movie * tmp;
		if(L->category==0){
			/*kaloyme tin sunartisi gia to malloc*/
			H_Back = create_category(&array_of_movies[0],L->info.mid,L->info.year,H_Back);
			tmp = L;
		
			

		}else if(L->category==1){
			S_back = create_category(&array_of_movies[1],L->info.mid,L->info.year,S_back);
			tmp = L;
		
		}else if(L->category==2){
			D_back = create_category(&array_of_movies[2],L->info.mid,L->info.year,D_back);
			tmp = L;
		
		}else if(L->category==3){
			/*prepei kapoy na krataw kai tin arxi tis listas! kai meta na dinw stin sunartisi W tin arxi kai to telos tis listas poy thelei gia na kanw anazitisi*/
			R_back = create_category(&array_of_movies[3],L->info.mid,L->info.year,R_back);
			tmp = L;
		
		}else if(L->category==4){
			Doc_back = create_category(&array_of_movies[4],L->info.mid,L->info.year,Doc_back);
			tmp = L;
		
		}else if(L->category==5){
			C_back = create_category(&array_of_movies[5],L->info.mid,L->info.year,C_back);
			tmp = L;
		
		}

		
		
		L=L->next;

	}
	
	printf("D \n");
	int i;
	for(i=0;i<6;i++){
		print_movie(array_of_movies[i], i);
		printf("\n");
	}

	printf("DONE\n");
	


	

	return;
}

/*
 * User watches movie - Event W
 *
 * Adds a new struct movie with information
 * corresponding to those of the movie with ID
 * mid to the top of the watch history stack
 * of user uid.
 *
 * Returns 0 on success, -1 on failure
 * (user/movie does not exist, malloc error)
 */
struct movie* search_mid(unsigned mid){
	
	struct movie * p_helper;
	int counter = 0;
	while(counter < 6){
	

		p_helper = array_of_movies[counter];
		while(p_helper!=NULL && p_helper->info.mid!=mid){
			
			p_helper=p_helper->next;
		}

		if(p_helper!=NULL)return p_helper;
		
			counter++;
		
		
	}
	/*ama den uparxei to movie epestrepse null*/
	return NULL;

}

struct user * search_user(int uid){
	phelper = NULL;
	helper = head_of_users;
	while(helper!=guard&&helper->uid!=uid){
		phelper=helper;
		helper=helper->next;
	}

	if(helper!=guard){
		return helper;
	}
	return NULL;
}

void Push(struct movie ** head, unsigned mid, unsigned year){
	struct movie * tainia = (struct movie *) malloc(sizeof(struct movie));
	if(tainia==NULL){
		exit(1);
	}

	tainia->info.mid = mid;
	tainia->info.year = year;
	
	tainia->next = *head; /*eisagwgi stin korifi ws stoiva*/
	*head = tainia;
}

int IsEmptyStack(struct movie **Top){
	if(*Top==NULL){
		return 1;
	}
	return 0;
}

struct movie* Pop(struct movie ** Top){
	if(IsEmptyStack(Top)==1){
		return NULL;
		/*na to thumamai*/
	}
	
	struct movie * p;
	p = *Top;

	
	*Top = p->next;

	
	return p;

}

int watch_movie(int uid, unsigned mid)
{
	
	struct movie * m = search_mid(mid);
	
	if(m == NULL){
		printf("Dwse swsto mid!\n");
		return -1;
	}

	struct user * xristis = search_user(uid);
	printf("W %d %d\n",uid, mid);
	Push(&(xristis->watchHistory),mid,m->info.year);
	struct movie * helper = xristis->watchHistory;
	printf("User %d Watch History = ",uid);
	while(helper!=NULL){
		printf("%d , ",helper->info.mid);
		helper=helper->next;
	}

	printf("\nDONE\n");
	 

	return 0;
}
/*
 * Suggest movies to user - Event S
 *
 * For each user in the users list with
 * id != uid, pops a struct movie from the
 * user's watch history stack, and adds a
 * struct suggested_movie to user uid's
 * suggested movies list in alternating
 * fashion, once from user uid's suggestedHead
 * pointer and following next pointers, and
 * once from user uid's suggestedTail pointer
 * and following prev pointers. This event
 * should be implemented with time complexity
 * O(n), where n is the size of the users list
 *
 * Returns 0 on success, -1 on failure
 */
struct suggested_movie * insert_head(struct suggested_movie ** head, unsigned mid, unsigned year, struct suggested_movie * last){

	struct suggested_movie * tainia = (struct suggested_movie*) malloc(sizeof(struct suggested_movie));
	if(tainia==NULL){
		exit(1);		
	}

	tainia->info.mid=mid;
	tainia->info.year=year;

	if(*head==NULL){
		/*eisagwgi stin arxi*/
		tainia->prev=NULL;
		tainia->next=*head;
		*head=tainia;
		last=tainia;
	}else{
		/*eisagwgi endiamesa tis listas*/
		tainia->next=NULL;
		tainia->prev=last;
		last->next=tainia;
		last=tainia;
	}

	return last;
	
}
struct suggested_movie* insert_tail(struct suggested_movie ** head, unsigned mid, unsigned year){
	struct suggested_movie * tainia = (struct suggested_movie*) malloc(sizeof(struct suggested_movie));
	if(tainia==NULL){
		exit(1);
	}
	tainia->info.mid=mid;
	tainia->info.year=year;

	tainia->prev=NULL;
	tainia->next=*head;
	
	/*an den einai to prwto stoixeio*/
	if(*head!=NULL){
		
		tainia->next->prev=tainia; 
		
	}
	/*molis teleiwsei mia eisagwgi bale ton head na deixnei sto teleutaio stoixeio*/
	*head=tainia;

	return tainia;

}

int suggest_movies(int uid){
	struct user * xristis = search_user(uid);	
	struct suggested_movie * last=NULL;
	unsigned mid;

	if(xristis==NULL){
		return -1;
	}

	int counter = 2;
	struct user * L = head_of_users;

	struct suggested_movie* tail=NULL;
	while(L!=guard){
		if(L->uid!=uid){
			/*dialegoume ap to watchhistory
			ama den einai empty*/
			if(IsEmptyStack(&L->watchHistory)==0){
				struct movie *m=Pop(&(L->watchHistory));
					
				if(counter%2==0){
					/*to teleutaio stoixeio to xreiazomaste gia na paei i lista pros ta deksia kai na thumomaste ti balame tin teleutaia fora*/
					last=insert_head(&(xristis->suggestedHead),m->info.mid,m->info.year,last);
					counter++;
				}else{
					/*proxwraei to head kanonika den xreiazomaste boithitiko pointer(temporary pointer), to kanoyme auto wste na exoun diaforetiki kateuthinsi i suggested_head me tin suggested_tail*/
					if(tail == NULL)
						tail = insert_tail(&(xristis->suggestedTail),m->info.mid,m->info.year);
					else
						insert_tail(&(xristis->suggestedTail),m->info.mid,m->info.year);
					counter++;

				}

			}
		}
		L=L->next;
	}


	

	/*exoume fillarei kai tis duo listes kai twra tis enwnoume se mia lista*/
	if(xristis->suggestedTail==NULL){
		xristis->suggestedTail=last;	
		return 0;
	}
	last->next=xristis->suggestedTail;	
	xristis->suggestedTail->prev=last;	

	xristis->suggestedTail=tail;

	struct suggested_movie * helper = xristis->suggestedHead;
	
	printf("S %d\nUser %d Suggested Movies = ",uid,xristis->uid);
	while(helper!=NULL){
		printf("%d, ",helper->info.mid);
		helper=helper->next;
	}
	
	printf("\n");
	printf("DONE\n");

	



	return 0;
	
}

/*
 * Filtered movie search - Event F
 *
 * User uid asks to be suggested movies
 * belonging to either category1 or category2
 * and with release year >= year. The resulting
 * suggested movies list must be sorted with
 * increasing order based on movie ID (as the
 * two category lists). This event should be
 * implemented with time complexity O(n + m),
 * where n, m are the sizes of the two category lists
 *
 * Returns 0 on success, -1 on failure
 */
int filtered_movie_search(int uid, movieCategory_t category1,
		movieCategory_t category2, unsigned year){

	printf("F %d %d %d %d\n",uid, category1, category2, year);
	struct movie * p1, *p2;
	p1 = array_of_movies[category1];
	p2 = array_of_movies[category2];

	struct suggested_movie *p3 = NULL;
	struct suggested_movie *tail3 = NULL;
	/*diatrexw kai tis duo listes oso kai oi 2 exoun stoixeia*/
	while(p1!=NULL && p2!=NULL){
		
		/*filtro
		opoios den mas kanei ton kanoyme ignore kai proxwrame*/
		if(p1->info.year>=year && p2->info.year>=year){

			
			if(p1->info.mid<p2->info.mid){
				/*bazw to p1 sti nea lista*/
				struct suggested_movie * kombos;
				kombos = (struct suggested_movie *) malloc(sizeof(struct suggested_movie));
				
				kombos->info.mid = p1->info.mid;
				kombos->info.year = p1->info.year;
				kombos->next = NULL;

				if(p3==NULL){
					/*an i lista einai adeia o neos kombos ginete kai head kai tail*/
					p3=kombos;
					tail3=kombos;
					kombos->prev=NULL;
					
				}else{
					tail3->next = kombos;/*epomenos tou teleytaiou*/
					kombos->prev = tail3;/*exei prev to tail*/
					tail3=kombos;
				}
				p1=p1->next;/*auton poy kanoyme eisagwgi proxwrame tin lista kai o allos menei stasimos mexri na ginei eisagwgi autos*/
			}else{
				/*bazw to p2 sti nea lista*/
				struct suggested_movie * kombos;
				kombos = (struct suggested_movie *) malloc(sizeof(struct suggested_movie));
				
				kombos->info.mid = p2->info.mid;
				kombos->info.year = p2->info.year;
				kombos->next = NULL;

				if(p3==NULL){
					/*an i lista einai adeia o neos kombos ginete kai head kai tail*/
					p3=kombos;
					tail3=kombos;
					kombos->prev=NULL;
					
				}else{
					tail3->next = kombos;/*epomenos tou teleytaiou*/
					kombos->prev = tail3;/*exei prev to tail*/
					tail3=kombos;
				}
				p2=p2->next;
			}

		}else if(p1->info.year < year){/*den mas kanei o enas*/
			p1 = p1->next;
		}else {
			p2 = p2->next;/*dn mas kanei o allos*/
		}
		/*an dn mas kanoyn kai oi 2 tautoxrona tha ginoyn ignore se 2 bimata*/ 
	
	}

	/*teleiwse i p1 lista kai vazw enapomeinanta stoixeia tis p2 sto p3*/
	if(p1==NULL){
		while(p2!=NULL){
			if(p2->info.year>=year){
			/*bazw to p2 sti nea lista*/
				struct suggested_movie * kombos;
				kombos = (struct suggested_movie *) malloc(sizeof(struct suggested_movie));
				
				kombos->info.mid = p2->info.mid;
				kombos->info.year = p2->info.year;
				kombos->next = NULL;

				if(p3==NULL){
					/*an i lista einai adeia o neos kombos ginete kai head kai tail*/
					p3=kombos;
					tail3=kombos;
					kombos->prev=NULL;
					
				}else{
					tail3->next = kombos;/*epomenos tou teleytaiou*/
					kombos->prev = tail3;/*exei prev to tail*/
					tail3=kombos;
				}
			}
			p2=p2->next;
		}
	}
/*teleiwse i p2 lista kai vazw enapomeinanta stoixeia tis p1 sto p3*/
	if(p2==NULL){
		while(p1!=NULL){
			if(p1->info.year>=year){
				

			/*bazw to p1 sti nea lista*/
				struct suggested_movie * kombos;
				kombos = (struct suggested_movie *) malloc(sizeof(struct suggested_movie));
				
				kombos->info.mid = p1->info.mid;
				kombos->info.year = p1->info.year;
				kombos->next = NULL;

				if(p3==NULL){
					/*an i lista einai adeia o neos kombos ginete kai head kai tail*/
					p3=kombos;
					tail3=kombos;
					kombos->prev=NULL;
					
				}else{
					tail3->next = kombos;/*epomenos tou teleytaiou*/
					kombos->prev = tail3;/*exei prev to tail*/
					tail3=kombos;
				}
			}
			p1=p1->next;
		}
	}

/*
και να ενωθεί με το τέλος της υπάρχουσας λίστας προτεινόμενων ταινιών
του χρήστη -εφόσον αυτή δεν είναι κενή, αλλιώς η λίστα προτεινόμενων ταινιών του χρήστη θα ισούται με τη νέα
λίστα.


*/



struct user * xristis =  search_user(uid);
if(xristis == NULL) return -1;

	if(p3!=NULL){
		
		if(xristis->suggestedTail!=NULL){
			p3->prev = xristis->suggestedTail;
			xristis->suggestedTail->next=p3;
			xristis->suggestedTail=tail3;
		}else{
			xristis->suggestedHead=p3;
			xristis->suggestedTail=tail3;
		}
	}
	

	struct  suggested_movie * pointer = xristis->suggestedHead;
	printf("User %d Suggested Movies = ",xristis->uid);
	while(pointer!=NULL){
		printf("%d, ",pointer->info.mid);
		pointer=pointer->next;
	}
	printf("\n");

	return 0;
}

/*
 * Take off movie - Event T
 *
 * Movie mid is taken off the service. It is removed
 * from every user's suggested list -if present- and
 * from the corresponding category list.
 */
void take_off_movie(unsigned mid){

	printf("T %d\n", mid);
	struct user * p = head_of_users;
	while(p!=guard){

		struct suggested_movie * p1 = p->suggestedHead;
		while(p1!=NULL){/*oles oi suggested movies tou xristi*/


			if(p1->info.mid==mid)
			{

				/*delete to p1*/
				if(p1->prev!=NULL){
					p1->prev->next=p1->next;/*enimerwnw ton proigoymeno moy oti feugw*/
				}else{/*feygei to head*/
					p->suggestedHead=p1->next;

				}
				

				if(p1->next!=NULL)
				{
					p1->next->prev=p1->prev;/*enimerwnw ton epomeno moy oti feugw*/
				}else{
					p->suggestedTail=p1->prev;
				}
				
				printf("%d removed from %d suggested list.\n", mid,p->uid);
				break;
			}


			p1=p1->next;
		}
		
		p=p->next;
	}

	/*delete apo tis tainies twn katigoriwn*/
	struct movie * p5;
	int i;
	for( i=0 ; i<6;i++){/*gia oles tis katigories*/
		p5 = array_of_movies[i];

		struct movie * p5_prev = NULL;
		while(p5!=NULL){/*gia oles tis tainies mias katigorias*/

			if(p5->info.mid==mid){
				/*estw oti einai to prwto stoixeio tis listas*/
				if(p5_prev==NULL){/*diagrafi prwtou komvou tis listaas*/
					array_of_movies[i]=p5->next;
				}else{/*endiamesos i teleytaios opou exei prev*/
					p5_prev->next=p5->next;
				}

				printf("Category list = ");
				/*ektypwnoume tis tainies tin katigoris tis sygkekrimenis*/
				struct movie *tmp=array_of_movies[i];
	
				while(tmp!=NULL){
							
					printf("%d, ",tmp->info.mid);
			
					tmp=tmp->next;
				}

				printf("\nDONE\n");

				return ;

				
			}

			/*prin proxwrisoume ston epomeno kombo thumomaste poy eimastan prin(epeidi exoyme mona sundedemeni kai den uparxei prev)*/
			p5_prev=p5;
			p5=p5->next;
		}
	}









	return;
}

/*
 * Print movies - Event M
 *
 * Prints information on movies in
 * per-category lists
 */
void print_movies(void){
	
		printf("M\n");
		printf("Categorized Movies:\n");
		struct movie *katigoria;
		int i;
	for( i=0;i<6;i++){
		int counter = 1;
		katigoria = array_of_movies[i];
		if(i==0){
			printf("Horror: ");
		}else if(i==1){
			printf("Sci-fi: ");
		}else if(i==2){
			printf("Drama: ");
		}else if(i==3){
			printf("Romance: ");
		}else if(i==4){
			printf("Documentary: ");
		}else{
			printf("Comedy: ");
		}
		while(katigoria!=NULL){
			
			printf("%d %d, ",katigoria->info.mid,counter);
			katigoria=katigoria->next;
			counter++;
			
		}
		printf("\n");
	}
	printf("DONE\n");

	return;
}

/*
 * Print users - Event P
 *
 * Prints information on users in
 * users list
 */
void print_users(void){

	struct user *  xristis = head_of_users;
	while(xristis!=guard){
		printf("%d:\n", xristis->uid);
		struct suggested_movie * p1 = xristis->suggestedHead;
		int counter_s =1;
		int counter_w=1;
		printf("\tSuggested: ");
		while(p1!=NULL){
			printf("%d %d, ",p1->info.mid,counter_s);
			counter_s++;
			p1=p1->next;
		}
		printf("\n");
		struct movie * p2 = xristis->watchHistory;
		printf("\tWatch History: ");
		while(p2!=NULL){
			printf("%d %d, ",p2->info.mid,counter_w);
			counter_w++;
			p2=p2->next;
		}
		printf("\n");

		xristis=xristis->next;
	}
	printf("DONE\n");

	return;
}

int main(int argc, char *argv[])
{
	FILE *event_file;
	char line_buffer[MAX_LINE];

	if (argc != 2) {
		fprintf(stderr, "Usage: %s <input_file>\n",
				argv[0]);
		exit(EXIT_FAILURE);
	}

	event_file = fopen(argv[1], "r");
	if (!event_file) {
		perror("fopen error for event file open");
		exit(EXIT_FAILURE);
	}

	init_structures();
	while (fgets(line_buffer, MAX_LINE, event_file)) {
		char *trimmed_line;
		char event;
		int uid;
		unsigned mid, year;
		movieCategory_t category1, category2;
		/*
		 * First trim any whitespace
		 * leading the line.
		 */
		trimmed_line = line_buffer;
		while (trimmed_line && isspace(*trimmed_line))
			trimmed_line++;
		if (!trimmed_line)
			continue;
		/* 
		 * Find the event,
		 * or comment starting with #
		 */
		if (sscanf(trimmed_line, "%c", &event) != 1) {
			fprintf(stderr, "Could not parse event type out of input line:\n\t%s",
					trimmed_line);
			fclose(event_file);
			exit(EXIT_FAILURE);
		}
		int done;
		switch (event) {
			/* Comment, ignore this line */
			case '#':
				break;
			case 'R':
				if (sscanf(trimmed_line, "R %d", &uid) != 1) {
					fprintf(stderr, "Event R parsing error\n");
					break;
				}
				done = register_user(uid);
				print_users_R(uid,done);
				break;
			case 'U':
				if (sscanf(trimmed_line, "U %d", &uid) != 1) {
					fprintf(stderr, "Event U parsing error\n");
					break;
				}
				done = unregister_user(uid);
				print_users_U(uid, done);
				break;
			case 'A':
				if (sscanf(trimmed_line, "A %u %d %u", &mid, &category1,
							&year) != 3) {
					fprintf(stderr, "Event A parsing error\n");
					break;
				}
				done = add_new_movie(mid, category1, year);
				print_newmovie(mid, category1, year,done);
				break;
			case 'D':
			
				distribute_new_movies();
				
				break;
			case 'W':
				if (sscanf(trimmed_line, "W %d %u", &uid, &mid) != 2) {
					fprintf(stderr, "Event W parsing error\n");
					break;
				}
				watch_movie(uid, mid);
				break;
			case 'S':
				if (sscanf(trimmed_line, "S %d", &uid) != 1) {
					fprintf(stderr, "Event S parsing error\n");
					break;
				}
				suggest_movies(uid);
				break;
			case 'F':
				if (sscanf(trimmed_line, "F %d %d %d %u", &uid, &category1,
							&category2, &year) != 4) {
					fprintf(stderr, "Event F parsing error\n");
					break;
				}
				filtered_movie_search(uid, category1, category2, year);
				break;
			case 'T':
				if (sscanf(trimmed_line, "T %u", &mid) != 1) {
					fprintf(stderr, "Event T parsing error\n");
					break;
				}
				take_off_movie(mid);
				break;
			case 'M':
				print_movies();
				break;
			case 'P':
				print_users();
				break;
			default:
				fprintf(stderr, "WARNING: Unrecognized event %c. Continuing...\n",
						event);
				break;
		}
	}
	fclose(event_file);
	destroy_structures();
	return 0;
}
