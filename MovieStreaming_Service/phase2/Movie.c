/*****************************************************
 * @file   Movie.c                                   *
 * @author Paterakis Giorgos <geopat@csd.uoc.gr>     *
 *                                                   *
 * @brief Implementation for Movie.h 				 *
 * Project: Winter 2023						         *
 *****************************************************/
#include "Movie.h"

/**
 * @brief Creates a new user.
 * Creates a new user with userID as its identification.
 *
 * @param userID The new user's identification
 *
 * @return 0 on success
 *         1 on failure
 */


void print_users2(int thesi){
	printf("Chain %d of Users:\n", thesi);
	user_t* helper = user_hashtable_p[thesi];
	while(helper!=NULL){
		printf("%d\n",helper->userID);
		helper=helper->next;
	}
	printf("DONE\n");
}

int register_user(unsigned int userID){
	if(user_hashtable_p == NULL){/*arxikopoihsh ginetai mono mia fora*/
		user_hashtable_p = (user_t**) malloc(sizeof(user_t*)*hashtable_size);
		int i;
		for(i=0;i<hashtable_size;i++){
			user_hashtable_p[i]=NULL;
		}
	}

	int thesi;
	thesi = hash(userID);
	if(user_hashtable_p[thesi]!=NULL){
		user_t* new_user = (user_t*)malloc(sizeof(user_t));
		new_user->userID = userID;
		new_user->history=NULL;
		new_user->next = user_hashtable_p[thesi];
		user_hashtable_p[thesi] = new_user;
			  
	}else{
		user_t* new_user = (user_t*)malloc(sizeof(user_t));
		new_user->userID = userID;
		new_user->history=NULL;
		user_hashtable_p[thesi] = new_user; 
		new_user->next=NULL;
	}

	print_users2(thesi);


	return 1;
 }
 
/**
 * @brief Deletes a user.
 * Deletes a user with userID from the system, along with users' history tree.
 *
 * @param userID The new user's identification
 *
 * @return 0 on success
 *         1 on failure
 */
void PostOrder(userMovie_t* p) { 
 if (p == NULL) return;
 PostOrder(p->lc);
 PostOrder(p->rc);
 free(p);
}
 int unregister_user(unsigned int userID){
	int thesi = hash(userID);
	user_t* p = user_hashtable_p[thesi];
	user_t* prev = NULL;
	while(p!=NULL){
	
		/*an einai prwto stoixeio*/
		if(p->userID==userID){
			if(p->history!=NULL){
				/*an uparxei to history diegrapse to me PostOrder*/
				PostOrder(p->history);
			}
			if(p==user_hashtable_p[thesi]){
				user_hashtable_p[thesi]=user_hashtable_p[thesi]->next;
			}else{
				prev->next = p->next;
				p->next = NULL;
			}

			print_users2(thesi);

			return 1;
		}
		prev = p;
		p=p->next;
	}

	return 0;
 }
 
 /**
 * @brief Add new movie to new release binary tree.
 * Create a node movie and insert it in 'new release' binary tree.
 *
 * @param movieID The new movie identifier
 * @param category The category of the movie
 * @param year The year movie released
 *
 * @return 1 on success
 *         0 on failure
 */
void InOrder(movie_t * p) {
/* p is a pointer to the root of a binary tree */
 if (p == NULL) return;
 InOrder(p->lc);
 printf("%d, ",p->movieID);
 InOrder(p->rc);
}
 void print_newreleasesTree(movie_t *new_releases){
	printf("New releases Tree:\n");
	movie_t * p = new_releases;
	InOrder(p);
	printf("\nDONE\n");

 }

 int add_new_movie(unsigned int movieID, int category, int year){
	movie_t * nea_tainia = (movie_t*)malloc(sizeof(movie_t));
	nea_tainia->movieID = movieID;
	nea_tainia->category = category;
	nea_tainia->year  = year;
	nea_tainia->watchedCounter = 0;
	nea_tainia->sumScore = 0;
	nea_tainia->lc = nea_tainia->rc = NULL;

	movie_t * p = new_releases;
	movie_t * prev = NULL;
	if(new_releases==NULL){
		new_releases = nea_tainia;
	}else{
		 
		while(p!=NULL){
			if(nea_tainia->movieID<p->movieID){
				prev = p;
				p=p->lc;
			}else if(nea_tainia->movieID>p->movieID){
				prev = p;
				p=p->rc;
			}else{
				/*uparxei idi to stoixeio..*/
				return 0;
			}
		}
		if(nea_tainia->movieID<prev->movieID){
			prev->lc = nea_tainia;
		}else{
			prev->rc = nea_tainia;
		}
	}
	print_newreleasesTree(new_releases);
	return 1;
 }
 
 /**
 * @brief Distribute the movies from new release binary tree to the array of categories.
 *
 * @return 0 on success
 *         1 on failure
 */

int counter1=0;
int counter2 = 0;
int counter3 = 0;
int counter4 = 0;
int counter5 = 0;
int counter6 = 0;



void InOrder_forarray(movie_t * p) {

 if (p == NULL) return;
 InOrder_forarray(p->lc);
 /*analoga me to ti katigoria einai auksanw ton sugkekrimeno counter!*/
 if(p->category == 0){
	counter1++;
 }else if(p->category == 1){
	counter2++;
 }else if(p->category == 2){
	counter3++;
 }else if(p->category == 3){
	counter4++;
 }else if(p->category == 4){
	counter5++;
 }else{
	counter6++;
 }
 InOrder_forarray(p->rc);
}
/*pername to index tou pinaka by reference*/
void InOrder_topothetisis(movie_t * p, int *index, movie_t *array[], int category){
	
 if (p == NULL) return;
 InOrder_topothetisis(p->lc, index, array,category);
 /*ama i tainia einai tis katigorias poy dwsame stin inorder topothetise tin ston pinaka tis*/
 if(p->category == category){
	array[*index] = p;
 	(*index)++;
 }

 InOrder_topothetisis(p->rc, index, array,category);

}
movie_t * makeTree( movie_t * p[] ,int arxi, int telos, movie_t * sentinel){
	 
    if(telos<arxi){
        return sentinel;
    }


	int middle = (arxi+telos)/2;
    
    movie_t * new_R = (movie_t*)malloc(sizeof(movie_t));

    new_R->movieID = p[middle]->movieID;
	new_R->category = p[middle]->category;
	new_R->year = p[middle]->year;
	new_R->watchedCounter = p[middle]->watchedCounter;
	new_R->sumScore = p[middle]->sumScore;
    
    new_R->lc = makeTree(p,arxi,middle-1,sentinel);
    new_R->rc = makeTree(p,middle+1,telos,sentinel);

    return new_R;
}

void InOrderD(movie_t * p, movie_t * sentinel) {
/* p is a pointer to the root of a binary tree */
 if (p == sentinel) return;
 InOrderD(p->lc, sentinel);
 printf("%d, ",p->movieID);
 InOrderD(p->rc,sentinel);
}

void Delete_newreleasestree(movie_t * p) { 

 if (p == NULL) return;
 Delete_newreleasestree(p->lc);
 Delete_newreleasestree(p->rc);
 free(p);
}
 

 int distribute_movies(void){
	InOrder_forarray(new_releases);
	 
	movie_t *Horror[counter1];
	movie_t *Sci_Fi[counter2];
	movie_t *Drama[counter3];
	movie_t *Romance[counter4];
	movie_t *Documentary[counter5];
	movie_t *Comedy[counter6];
	 
	int i = 0;
	InOrder_topothetisis(new_releases, &i, Horror, 0);
	/*to index prepei na allazei meta apo kathe diasxisi gia na min mperdeutoume..*/
	i=0;
	InOrder_topothetisis(new_releases, &i, Sci_Fi, 1);
	i=0;
	InOrder_topothetisis(new_releases, &i, Drama, 2);
	i=0;
	InOrder_topothetisis(new_releases, &i, Romance, 3);
	i=0;
	InOrder_topothetisis(new_releases, &i, Documentary, 4);
	i=0;
	InOrder_topothetisis(new_releases, &i, Comedy, 5);
	/*twra afou topothetisame tis tainies stous pinakes me binary algorithm tha ftiaksoume ta dentra 
	upsous O(logn)*/

	/*kanoyme malloc ti thesi tou pinaka*/
	categoryArray[0] = (movieCategory_t *)malloc(sizeof(movieCategory_t));
	categoryArray[1] = (movieCategory_t *)malloc(sizeof(movieCategory_t));
	categoryArray[2] = (movieCategory_t *)malloc(sizeof(movieCategory_t));
	categoryArray[3] = (movieCategory_t *)malloc(sizeof(movieCategory_t));
	categoryArray[4] = (movieCategory_t *)malloc(sizeof(movieCategory_t));
	categoryArray[5] = (movieCategory_t *)malloc(sizeof(movieCategory_t));

	movie_t *sentinel = (movie_t*)malloc(sizeof(movie_t));
	sentinel->movieID = -1;
	sentinel->year = 0;
	sentinel->watchedCounter = 0;
	sentinel->sumScore = 0;
	sentinel->lc = sentinel->rc = NULL;
	



	for(i=0 ; i<6;i++){
		categoryArray[i]->sentinel = sentinel;
	}

	categoryArray[0]->movie = makeTree( Horror,0 ,counter1-1, categoryArray[0]->sentinel);
	categoryArray[1]->movie = makeTree( Sci_Fi,0 ,counter2-1,categoryArray[1]->sentinel);
	categoryArray[2]->movie = makeTree( Drama,0 ,counter3-1,categoryArray[2]->sentinel);
	categoryArray[3]->movie = makeTree( Romance,0 ,counter4-1,categoryArray[3]->sentinel);
	categoryArray[4]->movie = makeTree( Documentary,0 ,counter5-1,categoryArray[4]->sentinel);
	categoryArray[5]->movie = makeTree( Comedy,0 ,counter6-1,categoryArray[5]->sentinel);
	
	 
	Delete_newreleasestree(new_releases);
	
	printf("Movie Category Array:\n");	
	for(i=0;i<6;i++){
		printf("Category %d: ",i);
		InOrderD(categoryArray[i]->movie,categoryArray[i]->sentinel);	
		printf("\n");
	}
	printf("DONE\n");
	
	return 1;
 }


 
 /**
 * @brief User rates the movie with identification movieID with score
 *
 * @param userID The identifier of the user
 * @param category The Category of the movie
 * @param movieID The identifier of the movie
 * @param score The score that user rates the movie with id movieID
 *
 * @return 0 on success
 *         1 on failure
 */
user_t * search_user(unsigned int userID){
	/*psaxnoume tin thesi tou pinaka*/
	int i = hash(userID);
	user_t * p = user_hashtable_p[i];
	while(p!=NULL && p->userID!=userID){
		p=p->next;
	}
	return p;
}

userMovie_t *  treeinsert(userMovie_t * R,int movieID, int category, int score){ 
    /*exoume 3 periptwseis otan den uparxei tpt, otan to stoixeio einai mikrotero kai otan einai megalutero*/
    userMovie_t * prev = NULL;
    userMovie_t * p = R;
    if(R==NULL){
        R = (userMovie_t *)malloc(sizeof(userMovie_t));
        R->movieID=movieID ; R->score = score ; R->category = category;
        R->lc=NULL;
        R->rc=NULL;
        R->parent = NULL;
        return R;
    }else{
        while(p!=NULL){
            
            if(movieID<p->movieID){
                
                /*to kleidi tou p einai fullo*/
                if(p->lc==NULL&&p->rc==NULL){
                    break;
                }
                prev=p;
                p=p->lc;
 
            }else{
                
                if(p->lc==NULL&&p->rc==NULL){
                    break;
                }
                prev=p;
                p=p->rc;
 
            }
        }

        /*ftiaxnw to dentraki*/
        userMovie_t * new_R = (userMovie_t*)malloc(sizeof(userMovie_t));
        new_R->lc=new_R->rc=NULL;
        
        userMovie_t * R_left = (userMovie_t *)malloc(sizeof(userMovie_t ));
        R_left->lc=R_left->rc=NULL;
        
        userMovie_t * R_right = (userMovie_t *)malloc(sizeof(userMovie_t ));
        R_right->lc=R_right->rc=NULL;
        
        new_R->lc = R_left;
        new_R->rc = R_right;
        R_left->parent = new_R;
        R_right->parent = new_R;
        
        /*thetw ta tria kleidia*/
        if(movieID>p->movieID){
            R_left->score = p->score ; R_left->movieID = p->movieID; R_left->category = p->category;
            new_R->score = score;  new_R->movieID = movieID; new_R->category = category;
            R_right->score = score; R_right->movieID = movieID; R_right->category = category;
        }else{
            R_left->score = score;   R_left->movieID = movieID; R_left->category = category;
            new_R->score = p->score;  new_R->movieID = p->movieID; new_R->category = p->category;
            R_right->score = p->score; R_right->movieID = p->movieID; R_right->category = p->category;
        }


        /*eisagwgh sto dentro ekei pou itane o p
        anti gia p vazw new_R*/

        if(prev!=NULL){
            if(prev->lc==p){
                prev->lc = new_R;
                new_R->parent = prev;
            }else if(prev->rc==p){
                prev->rc = new_R;
                new_R->parent = prev;
            }
            return R;
        }else{
            return new_R;
        }

    }

  }
  void InOrderW(userMovie_t * p){
	if (p == NULL) return;
 	InOrderW(p->lc);
 	printf("\t\t%d, %d\n",p->movieID,p->score);
 	InOrderW(p->rc);
  }
 

int watch_movie(unsigned int userID,unsigned int category, unsigned int movieID, int score){
	 movie_t * watched =  searchandreturn_movie(movieID, category);
	 movie_t * p = categoryArray[category]->movie;
	 if(watched!=NULL){
		 
		watched->watchedCounter+=1;
		watched->sumScore+=score;
		 

		 
	 
	 }else{
		return 0;
	 }

	 user_t * u = search_user(userID);

	if(u!=NULL){

		/*eisagwgi sto fuloprosanatolismeno history tou user u*/
		u->history = treeinsert(u->history,watched->movieID, watched->category, score);
		 
	}else{
		return 0;
	 }

	printf("History Tree of user %d:\n", userID);
	InOrderW(u->history);
	printf("DONE\n");






	 return 1;
 }
 
/**
 * @brief Identify the best rating score movie and cluster all the movies of a category.
 *
 * @param userID The identifier of the user
 * @param score The minimum score of a movie
 *
 * @return 0 on success
 *         1 on failure
 */
 int numMovies = 0;
 void InOrderF(movie_t * p, movie_t * sentinel, unsigned int score ) {
	/* p is a pointer to the root of a binary tree */
 	if (p == sentinel) return;
	InOrderF(p->lc,sentinel,score); 
	if(p->watchedCounter!=0){
 		if(((float)p->sumScore/p->watchedCounter)>=score){
			if(p->watchedCounter!=0){
				numMovies++; 
			}
 		}
	}
	InOrderF(p->rc,sentinel,score);
}

int arraymovie_i=0;
void Inorder_beforesort(movie_t * p, movie_t * sentinel,unsigned int score, movie_t** array ) {
/* p is a pointer to the root of a binary tree */
 	if (p == sentinel)  return;
 	Inorder_beforesort(p->lc, sentinel,score,array );
	if(p->watchedCounter!=0){
 		if(((float)p->sumScore/p->watchedCounter)>=score){
			if(p->watchedCounter!=0){
				array[arraymovie_i++] = p;
   			}
 		}
	}
	
	Inorder_beforesort(p->rc,sentinel,score,array );
}
 void swap(movie_t  ** a, movie_t ** b) {
    movie_t * temp = *a;
    *a = *b;
    *b = temp;
}

 void Heapify(movie_t * arr[], int n, int i) {
    int largest = i;       
    int left = 2*i + 1;   
    int right = 2*i + 2;

	 

	
	
    if (left < n){
		float mleft = (float)arr[left]->sumScore/arr[left]->watchedCounter;
		float mlargest = (float)arr[largest]->sumScore/arr[largest]->watchedCounter;
		if(mleft > mlargest)
        	largest = left;
    
	} 

    if (right < n){
		float mlargest = (float)arr[largest]->sumScore/arr[largest]->watchedCounter;
		float mright = (float)arr[right]->sumScore/arr[right]->watchedCounter;

		if(mright > mlargest)
        	largest = right;
	} 

    
    if (largest != i) {
        swap(&arr[i], &arr[largest]);
        Heapify(arr, n, largest);
    }
}

void heapSort(movie_t ** arr, int n) {
    int i;
    for (i = n/2 - 1; i>=0; i--)
        Heapify(arr, n, i);

    
    for (i = n-1; i>0; i--) {
        swap(&arr[0], &arr[i]); 
        Heapify(arr, i, 0);    
    }
}

 int filter_movies(unsigned int userID, unsigned int score){
	int i; 
	 
	numMovies=0; 
	InOrderF(categoryArray[0]->movie,categoryArray[0]->sentinel,score );	
	InOrderF(categoryArray[1]->movie,categoryArray[1]->sentinel,score );	
	InOrderF(categoryArray[2]->movie,categoryArray[2]->sentinel,score );	
	InOrderF(categoryArray[3]->movie,categoryArray[3]->sentinel,score );	
	InOrderF(categoryArray[4]->movie,categoryArray[4]->sentinel,score );	
	InOrderF(categoryArray[5]->movie,categoryArray[5]->sentinel,score );	
 	movie_t ** helperarray;
	arraymovie_i=0;

	printf("%d\n",numMovies);
	helperarray = (movie_t **)malloc(numMovies*sizeof(movie_t*)); 
	
	Inorder_beforesort(categoryArray[0]->movie,categoryArray[0]->sentinel,score,helperarray);
	Inorder_beforesort(categoryArray[1]->movie,categoryArray[1]->sentinel,score,helperarray);
	Inorder_beforesort(categoryArray[2]->movie,categoryArray[2]->sentinel,score,helperarray);
	Inorder_beforesort(categoryArray[3]->movie,categoryArray[3]->sentinel,score,helperarray);
	Inorder_beforesort(categoryArray[4]->movie,categoryArray[4]->sentinel,score,helperarray);
	Inorder_beforesort(categoryArray[5]->movie,categoryArray[5]->sentinel,score,helperarray);
 				
	
	heapSort(helperarray, numMovies);
	printf("\n");
	for(i=0;i<numMovies;i++){
		printf(" %d, %.2f ",helperarray[i]->movieID,((float)helperarray[i]->sumScore/helperarray[i]->watchedCounter));
	}

	printf("\n");
	return 1;
 }
 
/**
 * @brief Find movies from categories withn median_score >= score t
 *
 * @param userID The identifier of the user
 * @param category Array with the categories to search.
 * @param score The minimum score the movies we want to have
 *
 * @return 0 on success
 *         1 on failure
 */
userMovie_t * FindNextLeaf(userMovie_t * leaf){
	userMovie_t * tmp;
	userMovie_t * prev=NULL;
	
	if(leaf==NULL)return NULL;
	
	tmp = leaf->parent;

	if(tmp==NULL)return NULL;

	/*1i periptwsi o kombos einai aristero paidi tou patera*/
	if(tmp->lc == leaf){
		 
		tmp = tmp->rc;
		while(tmp!=NULL){
			prev = tmp;
			tmp = tmp->lc;	
 		}

		if(prev!=NULL)return prev;
		
	}else{ /*2i periptwsi eisai deksi paidi tou patera*/
		
		while(tmp!=NULL && leaf==tmp->rc){
			leaf=leaf->parent;
			tmp=tmp->parent;
		}

		if(tmp == NULL)return NULL;

		if(tmp->lc == leaf){
		 
			tmp = tmp->rc;
			while(tmp!=NULL){
				prev = tmp;
				tmp = tmp->lc;	

			}
			if(prev!=NULL)return prev;
		}
		
	}
	return NULL;
}

int user_stats(unsigned int userID){
	user_t * xristis = search_user(userID);
	float ScoreSum = 0;
	float MScore;
	int counter = 0;
	if(xristis == NULL)return 0;

	if(xristis->history == NULL)return 0;

	userMovie_t * p = xristis->history;
	
	while(p->lc!=NULL){
		p=p->lc;
	}

	while(p){
		ScoreSum+=p->score; 
		counter++;
		p=FindNextLeaf(p);
	}

	MScore = ((float)ScoreSum/counter);
	printf("%d %.2f\n", xristis->userID, MScore);
	printf("DONE\n");

	return 1;
 }
 
/**
 * @brief Search for a movie with identification movieID in a specific category.
 *
 * @param movieID The identifier of the movie
 * @param category The category of the movie
 *
 * @return 0 on success
 *         1 on failure
 */

 int search_movie(unsigned int movieID, int category){
	movie_t * p = categoryArray[category]->movie;
	/*bazoume ston sentinel auto poy psaxnoume*/
	categoryArray[category]->sentinel->movieID = movieID;
	while(p->movieID!=movieID){
		if(movieID<p->movieID){
			p=p->lc;
		}else if(movieID>p->movieID){
			p=p->rc;
		}
	}

	if(p==categoryArray[category]->sentinel){
		return 0;
	}
	printf("%d %d %d\n",movieID, category,p->year);
	return 1;
 }




  movie_t * searchandreturn_movie(unsigned int movieID, int category ){
	movie_t * p = categoryArray[category]->movie;
	/*bazoume ston sentinel auto poy psaxnoume*/
	categoryArray[category]->sentinel->movieID = movieID;
	while(p->movieID!=movieID){
		if(movieID<p->movieID){
			p=p->lc;
		}else if(movieID>p->movieID){
			p=p->rc;
		}
	}
	 
	if(p==categoryArray[category]->sentinel){
		return NULL;
	}
	 
	 
	 
	return p;
	 
 }
 
 /**
 * @brief Prints the movies in movies categories array.
 * @return 0 on success
 *         1 on failure
 */

 int print_movies(void){
	int i ;
	printf("Movie Category Array:\n");	
	for(i=0;i<6;i++){
		printf("Category %d: ",i);
		InOrderD(categoryArray[i]->movie,categoryArray[i]->sentinel);	
		printf("\n");
	}
	printf("DONE\n");
	 return 1;
 }
 
  /**
 * @brief Prints the users hashtable.
 * @return 0 on success
 *         1 on failure
 */

 int print_users(void){
	user_t * helper;
	int  i;
	for(i=0;i<hashtable_size;i++){
		helper = user_hashtable_p[i];
		if(!helper)continue;
		printf("Chain %d of Users:\n", i);
		/*helper = user_hashtable_p[i];*/
		while(helper!=NULL){
			printf("\t%d\n",helper->userID);
			printf("\tHistory Tree of user %d:\n",helper->userID);
			InOrderW(helper->history);
			helper=helper->next;
		}
	}
	printf("DONE\n");
	 
	 return 1;
 }
 
