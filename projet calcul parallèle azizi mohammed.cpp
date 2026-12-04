#include<mpi.h>
#include<iostream>
#include <chrono>
#include<random>
#include <cassert>
#include <algorithm>


using std::cout;
using std::endl;

constexpr int taille_individus{4};
constexpr int taille_population{6};
constexpr double probabilite_mutation{0.01};
constexpr int generation_isolee{4};
constexpr int max_generations{100};
constexpr int nbParents_selectioner{3};
static std::random_device rd;
static std::mt19937 gen(rd());

bool evenement(double probabilite) {
    std::bernoulli_distribution dist(probabilite);
    return dist(gen);
}

int randomInt0toN(int n) {
    std::uniform_int_distribution<int> dist(0, n);
    return dist(gen);
}

//--------- gestion population :
int* creeIndividus(){
  return  new int[taille_individus];
}
int** creePopulation(){
  int **population = new int*[taille_population];
  for(int i=0;i<taille_population;i++){
    population[i] = creeIndividus();
  }
  return population;
}
void initPopulation(int** population){
    for(int i=0;i<taille_population;i++){
       int valeurs[taille_individus] = {0, 1, 2, 3};
      for(int j=0;j<taille_individus;j++){
        population[i][j] = valeurs[j];
      }
    }
}


void affPopulation(int **population){
      for(int i=0;i<taille_population;i++){
        cout << "[";
        for(int j=0;j<taille_individus;j++){
          cout << " " << population[i][j]  ;
          if(j != taille_individus -1){
            cout <<"," ;
          }
        }
        cout << "]" <<endl;
         }
}

void supprimerPopulation(int** population){
    for(int i=0;i<taille_population;i++){
        delete [] population[i];
    }
    delete[] population;
}
// --------------------------------------------

// calculer le nombre totale paires des reins qui produit un conflit
int conflits(int* ind){
  int nb_conflits = 0;
  for(int i=0;i<taille_individus;i++){
    for(int j=i+1;j<taille_individus;j++){
       int distance = abs(j-i);
        if( ind[i] == ind[j] + distance || ind[i] == ind[j] - distance ){
            nb_conflits+=1;
        }
      }
  }
  return nb_conflits;
}

int reinsBienPositionner(int* ind){
  int  reinsBienPositionner = 0;
  for(int i=0;i<taille_individus;i++){
    bool estEnConflit = false;
    for(int j=0;j<taille_individus;j++){
       int distance = abs(j-i);
        if(i!=j &&  (ind[i] == ind[j] + distance || ind[i] == ind[j] - distance )){
            estEnConflit = true;
            break;
        }
      }
      if(!estEnConflit){
        reinsBienPositionner++;
      }
  }
  return reinsBienPositionner;
}


double degreAdaptation(int* ind) {
    int nbConflits = conflits(ind);
    int nbReinsBienPositionner = reinsBienPositionner(ind);
    double conflicts_normaliser = 1.0 - (nbConflits / 6.0);
    double reins_normaliser = nbReinsBienPositionner / 4.0;
    return 0.6 *conflicts_normaliser+ 0.4 * reins_normaliser;
}


void mutation(int** population){
    for(int i=0;i<taille_population;i++){
      if(evenement(0.1)){
        int gene1 = randomInt0toN(3);
        int gene2 = randomInt0toN(3);
        std::swap(population[i][gene1],population[i][gene2]);
      }
    }
}

// post condition pas de dublons dans les parents
void croisement(int *parent1,int *parent2,int *enfant,int pointCroisement){
  bool estUtiliser[taille_individus] = {false};

  for (int i = 0; i < pointCroisement; i++) {
        enfant[i] = parent1[i];
        estUtiliser[parent1[i]] = true;
  }

  for(int i=pointCroisement;i<taille_individus;i++){
    if(!estUtiliser[parent2[i]]){
      enfant[i] = parent2[i];
      estUtiliser[parent2[i]] = true;
    }
    else{
      for(int j=0;j<taille_individus;j++){
        if(!estUtiliser[j]){
          enfant[i] = j;
          estUtiliser[j] = true;
          break;
        }
      }
    }

  }
}




/*  si touts les contraints sont satisfait retourne l'index de la population
   -1 sinon
**/
int estTerminer(int** population){
  for(int i=0;i<taille_population;i++){
    int nbConflits = conflits(population[i]);
    if(nbConflits == 0){
      return i;
    }
  }
  return -1;
}
// selectioner le parent par la methode tu tournoi
int  selection(int** population){
  int indexsDesIndividus[nbParents_selectioner] =  {0};
  //selectioner des parents par hasard;
  for(int i=0;i<nbParents_selectioner;i++){
    indexsDesIndividus[i] = randomInt0toN(nbParents_selectioner);
  }

  int meilleureParent = indexsDesIndividus[0];
  double meilleureDegreAdaptation = degreAdaptation(population[0]);

  for(int i=1;i<nbParents_selectioner;i++){
    double dA = degreAdaptation(population[indexsDesIndividus[i]]);
    if(dA > meilleureDegreAdaptation){
      meilleureParent = indexsDesIndividus[i];
      meilleureDegreAdaptation = dA;
    }
  }
  return meilleureParent;
}

int topIndividu(int** population){
  int meilleureInd = 0;
  double meilleureDegreAdaptation = degreAdaptation(population[0]);

  for(int i=1;i<nbParents_selectioner;i++){
    double dA = degreAdaptation(population[i]);
    if(dA > meilleureDegreAdaptation){
      meilleureInd = i;
      meilleureDegreAdaptation = dA;
    }
  }
  return meilleureInd;
}

int pireIndividu(int** population){
  int pireInd = 0;
  double pireDegreAdaptation = degreAdaptation(population[0]);

  for(int i=1;i<nbParents_selectioner;i++){
    double dA = degreAdaptation(population[i]);
    if(dA > pireDegreAdaptation){
      pireInd = i;
      pireDegreAdaptation = dA;
    }
  }
  return pireInd;
}


void generGeneration(int** population,int** nvPopulation){
  for(int i=0;i<taille_population;i++){
    int parent1 = selection(population);
    int parent2 = selection(population);
    int pointCoisement = randomInt0toN(3);
    croisement(population[parent1],population[parent2],nvPopulation[i],pointCoisement);
  }
    mutation(nvPopulation);
}





void start(int argc,char *argv[]){
  MPI_Init(&argc,&argv);
  int rank,nb_procs;
  MPI_Status status;
  MPI_Comm_size(MPI_COMM_WORLD, &nb_procs);
  MPI_Comm_rank(MPI_COMM_WORLD, &rank);

  int** population = creePopulation();
  int** nvPopulation =creePopulation();
   initPopulation(population);

  for(int gen=0;gen<max_generations ;gen++){
    int termine = estTerminer(population);
    if(termine != -1){
      //aff top individus ;
      cout << "rank : " << rank << " , genration : "<<gen << " , Solution : [ ";
      for(int i=0;i<taille_individus;i++){
          cout << population[termine][i] << " ,";

      }
      cout << "]" <<endl;
      break;
     
    }


    // remplacement les enfants remplace touts les parents
    generGeneration(population,nvPopulation);
    std::swap(population,nvPopulation);
    if(gen % generation_isolee == 0){
      // migration de top individu et le remplacer par le mauvai individus;'
      int indexTopInd = topIndividu(population);
      int indexPirInd = pireIndividu(population);

      int suivant = (rank + 1) % nb_procs;
      int precedent = (rank - 1 + nb_procs) %nb_procs;
      
      MPI_Sendrecv(
        population[indexTopInd],taille_individus,MPI_INT,suivant,2004,
        population[indexPirInd],taille_individus,MPI_INT,precedent,2004,
                    MPI_COMM_WORLD,&status);

    }
  }


  MPI_Barrier(MPI_COMM_WORLD);
  supprimerPopulation(population);
  supprimerPopulation(nvPopulation);
  MPI_Finalize();

}

void testPopulation(){
  int** population = creePopulation();
  initPopulation(population);
  affPopulation(population);
  cout << "mutation : \n";
  mutation(population);
  affPopulation(population);
  supprimerPopulation(population);
}
void testProbabilite(){
  assert(evenement(0) == 0);
  assert(evenement(1) == 1);
  cout << "probabilite fonctionne bien\n";

}
void testNbConflits(){
  cout << "Test Nb Conflits";
  int ind[taille_individus] = {1,2,3,4};
  int nbConflits  = conflits(ind);
  assert(nbConflits== 6);


  int ind2[taille_individus] = {2,1,3,4};
  nbConflits  = conflits(ind2);
  assert(nbConflits == 2);


  int ind3[taille_individus] = {2,4,3,1};
  nbConflits  = conflits(ind3);
  assert(nbConflits == 1);


}
void testReinsBienPositionner(){
    cout << "Reins Bien Positionner \n";
  int ind[taille_individus] = {1,2,3,4};
  int nbReins  = reinsBienPositionner(ind);
  assert(nbReins== 0);


  int ind2[taille_individus] = {2,1,3,4};
  nbReins  = reinsBienPositionner(ind2);
  assert(nbReins == 0);


  int ind3[taille_individus] = {2,4,3,1};
  nbReins  = reinsBienPositionner(ind3);
  assert(nbReins == 2);

}
void testCoisement(){
  int p11[taille_individus] = {0,1,2,3};
  int p12[taille_individus] = {3,2,1,0};
  int c1[taille_individus] =  {0,0,0,0};
  int r1[taille_individus] =  {0,1,2,3};
  int pointCoisement = 2;
  croisement(p11,p12,c1,pointCoisement);
  for(int i=0;i<taille_individus;i++){
    int ri = r1[i];
    int ci = c1[i];
    if(ci != ri)
      std::cout << "Assertion failed at i=" << i << ": c[i]=" << ci << ", ri=" << ri << std::endl;
    assert(ci == ri);
  }



  int p21[taille_individus] = {3,1,2,0};
  int p22[taille_individus] = {2,1,0,3};
  int c2[taille_individus] = {0,0,0,0};
  int r2[taille_individus] = {3,1,0,2};
  croisement(p21,p22,c2,pointCoisement);
  for(int i=0;i<taille_individus;i++){
    int ri = r2[i];
    int ci2 = c2[i];
    if(ci2 != ri)
      std::cerr << "Assertion failed at i=" << i << ": c[i]=" << ci2 << ", ri=" << ri << std::endl;
    assert(ci2 == ri );
  }

}
void test(){
    testPopulation();
    testProbabilite();
    testNbConflits();
    testReinsBienPositionner();
    testCoisement();
}

int main(int argc,char *argv[]){
  cout <<"probleme 4 reins" << endl;
  start(argc,argv);
  return 0;
}