#include <stdio.h>
#include <Windows.h>
#include <crtdbg.h>

#include "Lib/vector.h"
#define NB_IT 100000
#define NB_VAL_IN_VECT1 11
#define NB_IT_SWAP 100000

const char* prec[] = {"s","ms","us","ns"};

void show_time(double* time){
      char prec_cpt = 0;
      while(prec_cpt <3 && *time < 1){
            *time *= 1000;
            prec_cpt++;
      }
      printf("Time:%.4f%s\n", *time, prec[prec_cpt]);
}

void print_size_t(const void* elem){printf("%zd", *(size_t*)elem);}
void print_char(const void* elem){printf("%c", *(char*)elem);}
void print_float(const void* elem){printf("%.4f",*(float*)elem);}
void print_int(const void* elem){printf("%d", *(int*)elem);}
void print_uint(const void* elem){printf("%u", *(unsigned int*)elem);}
bool sort_char(const void* elem1, const void* elem2){
      return *(char*)elem1 > *(char*) elem2;
}
bool sort_char2(const void* elem1, const void* elem2){
      if((*(char*)elem1 > 'l' && *(char*)elem2 > 'l') ||
         (*(char*)elem1 <= 'l' && *(char*)elem2 <= 'l'))
            return *(char*)elem1 > *(char*) elem2;
      else if(*(char*)elem1 > 'l'){
            return false;
      }else{
            return true;
      }
}




void test0_ALL(){
      LARGE_INTEGER freq, start, end;
      QueryPerformanceFrequency(&freq);
      QueryPerformanceCounter(&start);
     
      Vector vect = vect_init(sizeof(size_t));
      for(size_t i=0; i<NB_VAL_IN_VECT1 ; i++){
            size_t val = i*i;
            vect_push_back(&vect, &val, sizeof(val));
      }
      Vector vect2 = vect_copy(&vect);
      //vect_show(&vect, print_size_t);
      vect_pop(&vect);
      //vect_show(&vect, print_size_t);
      vect_pop(&vect);
      vect_show(&vect, print_size_t);
      vect_erase(&vect, 1, 5);
      vect_show(&vect, print_size_t);

      vect_resize(&vect2, 5);
      //vect_show(&vect2, print_size_t);
      vect_resize(&vect2, 11);
      //vect_show(&vect2, print_size_t);


      Vector vect3 = vect_init_size(sizeof(size_t),4);
      
      //vect_show(&vect3, print_size_t);

      size_t val_to_insert = 1502;
      vect_insert(&vect3, 2, &val_to_insert, sizeof(val_to_insert));
      //vect_show(&vect3, print_size_t);
      
      vect_free(&vect);
      vect_free(&vect2);
      vect_free(&vect3);


      // char tab[] = {'h','e','l','l','o'};
      char tab[] = "abcdefghijklmnopqrstuvwxyz";
      size_t sz = sizeof(tab)/sizeof(tab[0]);
      Vector vect4 = vect_init_tab(&tab, sizeof(tab)/sizeof(tab[0]), sizeof(char));
      //vect_show(&vect4, print_char);
      vect_pop(&vect4);
      //vect_show(&vect4, print_char);
      vect_sort(&vect4, sort_char);
      //vect_show(&vect4, print_char);
      vect_sort(&vect4, sort_char2);
      //vect_show(&vect4, print_char);

      vect_free(&vect4);
      QueryPerformanceCounter(&end);
      double time = (double)(end.QuadPart - start.QuadPart) / freq.QuadPart;
      show_time(&time);
}

void Test1_swap(){
      printf("=============Test14 SWAP=================\n");
      LARGE_INTEGER freq, start, end;
      QueryPerformanceFrequency(&freq);
      
      float tab[] = {1.0f,2.0f,5.1235f,4.0f};
      Vector vect = vect_init_tab(tab, 4, sizeof(float));
      vect_show(&vect, print_float);

      QueryPerformanceCounter(&start);
      for(unsigned int i=0; i<NB_IT_SWAP; i++){
            vect_swap(&vect, 0, 2);
      }
      QueryPerformanceCounter(&end);
      double time = (double)(end.QuadPart - start.QuadPart) / freq.QuadPart;
      show_time(&time);

      QueryPerformanceCounter(&start);
      void* buffer = malloc(vect.elem_size);
      for(unsigned int i=0; i<NB_IT_SWAP; i++){
            vect_swap_buffer(&vect, 0, 2, buffer);
      }
      free(buffer);
      QueryPerformanceCounter(&end);
      time = (double)(end.QuadPart - start.QuadPart) / freq.QuadPart;
      show_time(&time);

      vect_show(&vect, print_float);


}

bool remove_if_test2(const void* elem){
      return *(int*)elem > 0;
}

bool sort_int_dec(const void* elem1, const void* elem2){
      return *(int*)elem1 > *(int*) elem2;
}
void Test2_remove_if(){
      printf("==============Test2 Remove_if================\n");
      int tab[] = {-1,-10,5,6,-1,0};
      Vector vect = vect_init_tab(tab, 6, sizeof(int));
      printf("Vect initial: ");
      vect_show(&vect, print_int);

      vect_sort(&vect, sort_int_dec);
      printf("Vect trié: ");
      vect_show(&vect, print_int);

      size_t pos = vect_remove_if(&vect, remove_if_test2);
      printf("Vect remove_if: ");
      vect_show(&vect, print_int);

      vect_erase(&vect, pos, vect.len -1);
      printf("Vect erase: ");
      vect_show(&vect, print_int);

      vect_free(&vect);
}

bool sort_uint_croi(const void* elem1, const void* elem2){
      return *(unsigned int*)elem1 < *(unsigned int*) elem2;
}
void Test3_unique(){
      unsigned int tab[] = {1,1,2,3,3,1};
      Vector vect = vect_init_tab(tab, 6, sizeof(unsigned int));
      vect_show(&vect, print_uint);

      size_t pos = vect_unique(&vect);
      vect_show(&vect, print_uint);

      vect_erase(&vect, pos, vect.len-1);
      vect_show(&vect, print_uint);

      vect_free(&vect);

      printf("===Vect1===\n");
      Vector vect1 = vect_init_tab(tab, 6, sizeof(unsigned int));
      vect_show(&vect1, print_uint);

      vect_sort(&vect1, sort_uint_croi);
      vect_erase(&vect1, vect_unique(&vect1), vect1.len-1);
      vect_show(&vect1, print_uint);

      vect_free(&vect1);
}

#define NB_IT_PERF_TEST4 1000000
void Test4_perf_factor_doubling(){
      LARGE_INTEGER freq, start, end;
      QueryPerformanceFrequency(&freq);
      int val = 4;
      Vector vect = vect_init(sizeof(int));
      QueryPerformanceCounter(&start);
      for(size_t i=0; i<NB_IT_PERF_TEST4; i++){
            
            vect_push_back(&vect, &val, sizeof(val));
      }
      QueryPerformanceCounter(&end);
      double time = (double)(end.QuadPart - start.QuadPart) / freq.QuadPart;
      show_time(&time);
      vect_free(&vect);  
}


void Test5_buff_circl(){
      int tab[] = {1,2,3,4,5};
      Vector vect = vect_init_tab(tab, 5, sizeof(int));
      vect_show(&vect, print_int);
      for(int i=6; i<20; i++){
            vect_push_back_pop_front(&vect, &i, sizeof(int));
            vect_show(&vect, print_int);
      }
      vect_free(&vect);
}

void Test6_pop_front(){
      int tab[] = {1,2,3,4,5};
      Vector vect = vect_init_tab(tab, 5, sizeof(int));
      vect_show(&vect, print_int);
      for(int i=0; i<3; i++){
            vect_pop_front(&vect);
            vect_show(&vect, print_int);
      }
      vect_free(&vect);

      int tab2[] = {1,2,3,4,5};
      vect = vect_init_tab(tab2, 5, sizeof(int));
      vect_show(&vect, print_int);
      vect_pop_idx(&vect, 1);
      vect_show(&vect, print_int);
      
      vect_free(&vect);
}

int main(){
      
      // test0_ALL();
      // Test1_swap();
      // Test2_remove_if();
      // Test3_unique();
      // Test4_perf_factor_doubling();
      // Test5_buff_circl();
      Test6_pop_front();
      if (_CrtDumpMemoryLeaks()) {
            printf("Fuites memoire !\n");
      }
      return 0;
}