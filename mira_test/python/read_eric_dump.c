//
// read_eric_dump.c
//
// read a dump file created by eric_dump2.py and print

#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <ctype.h>

#define FILE_MAGIC 0xf0cacc1a
#define SUM_MAGIC 0xdeadbeef
#define BFI_MAGIC 0xabadcafe

int main( int argc, char *argv[]) {
  uint32_t dat;
  uint32_t addr = 0;
  uint32_t nsum;
  double bfi;

  char *input_file = NULL;
  FILE *fp;

  int print_bfi = 0;
  int print_sums = 0;

  if( argc < 2) {
    printf("usage: read_eric_dump <data_file> -b -s\n");
    printf("  -b    print BFI as floats\n");
    printf("  -s    print sums, sum^2 as ints\n");
    exit(1);
  }

  // process any command-line arguments
  if( argc > 1) {
    for( int i=1; i<argc; i++) {
      if( *argv[i] == '-') {	// options start with '-'
	switch( toupper( argv[i][1])) {
	case 'B':
	  print_bfi = 1;
	  break;
	case 'S':
	  print_sums = 1;
	  break;
	default:
	  printf("Unknown option %s\n", argv[i]);
	  exit(1);
	}
      } else {
	input_file = argv[i];
      }
    }
  }

  if( !input_file) {
    printf("Need an input file\n");
    exit(1);
  }
  
  if( (fp = fopen( input_file, "rb")) == NULL) {
    printf("Can't open %s\n", argv[1]);
    exit(1);
  }

  while( fread( &dat, sizeof(dat), 1, fp) == 1) {

    if( addr == 0 && dat != FILE_MAGIC) {
      printf("Expected 0x%08x, saw 0x%08x at start of file\n", FILE_MAGIC, dat);
      exit(1);
    }

    switch( dat) {

    case FILE_MAGIC:
      break;
      
    case SUM_MAGIC:
      fread( &nsum, sizeof(nsum), 1, fp);

      if( print_sums)
	printf("# Sums (%d)\n", nsum);
      for( int i=0; i<nsum; i++) {
	fread( &dat, sizeof(dat), 1, fp); /* get sum */
	if( print_sums)
	  printf("%d\n", dat);
      }
      if( print_sums)
	printf("# Sum_sq (%d)\n", nsum);
      for( int i=0; i<nsum; i++) {
	fread( &dat, sizeof(dat), 1, fp); /* get sum */
	if( print_sums)
	  printf("%d\n", dat);
      }
      break;

    case BFI_MAGIC:
      fread( &bfi, sizeof(bfi), 1, fp);
      if( print_bfi)
	printf("%f\n", bfi);
      break;

    default:
      printf("Expected 0x%08x or 0x%08x, saw 0x%08x at addr 0x%x\n",
	     SUM_MAGIC, BFI_MAGIC, dat, addr);
      exit(1);
    }

    addr += 4;
  }
}
