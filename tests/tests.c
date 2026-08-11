#include <stdio.h>
#include "types.h"
#include "word.h"
#include <string.h>
int tests_run = 0;
int tests_failed = 0;

#define MU_ASSERT(message, test) do { \
    tests_run++; \
    if (!(test)) { \
        printf("[FAIL] %s (line %d)\n", message, __LINE__); \
        tests_failed++; \
    } \
} while (0)

void testXOR()
{
    static char*test_vectors[30][3]={
    {"00000000","00000000","00000000"},
    {"FFFFFFFF","00000000","FFFFFFFF"},
    {"12345678","87654321","95511559"},
    {"DEADBEEF","CAFEBABE","14530451"},
    {"01020304","04030201","05010105"},
    {"AAAAAAAA","55555555","FFFFFFFF"},
    {"11111111","22222222","33333333"},
    {"F0F0F0F0","0F0F0F0F","FFFFFFFF"},
    {"A1B2C3D4","1A2B3C4D","BB99FF99"},
    {"99887766","11223344","88AA4422"},
    {"ABCDEF01","10FEDCBA","BB3333BB"},
    {"13579BDF","2468ACE0","373F373F"},
    {"00FF00FF","FF00FF00","FFFFFFFF"},
    {"44556677","33221100","77777777"},
    {"9ABCDEF0","0FEDCBA9","95511559"},
    {"0000000000000000","0000000000000000","0000000000000000"},
    {"FFFFFFFFFFFFFFFF","0000000000000000","FFFFFFFFFFFFFFFF"},
    {"1111111111111111","2222222222222222","3333333333333333"},
    {"AAAAAAAAAAAAAAAA","5555555555555555","FFFFFFFFFFFFFFFF"},
    {"0102030405060708","0807060504030201","0905050101050509"},
    {"1122334455667788","8877665544332211","9955551111555599"},
    {"AABBCCDDEEFF0011","1100FFEEDDCCBBAA","BBBB33333333BBBB"},
    {"F0F0F0F0F0F0F0F0","0F0F0F0F0F0F0F0F","FFFFFFFFFFFFFFFF"},
    {"1234567812345678","8765432187654321","9551155995511559"},
    {"0011223344556677","7766554433221100","7777777777777777"},
    {"9999999999999999","8888888888888888","1111111111111111"},
    {"ABCDEF0123456789","10FEDCBA98765432","BB3333BBBB3333BB"},
    {"4444444444444444","2222222222222222","6666666666666666"},
    {"ABABABABABABABAB","CDCDCDCDCDCDCDCD","6666666666666666"},
    {"FFFFFFFFFFFFFFFF","FFFFFFFFFFFFFFFF","0000000000000000"}
    };

    int total_rows = sizeof(test_vectors) / sizeof(test_vectors[0]);

    for (int i = 0; i < total_rows; i++) {
        char *hex1 = test_vectors[i][0];
        char *hex2 = test_vectors[i][1];
        char *expected_xor = test_vectors[i][2];
        WordSizes size = i < total_rows/2 ? S32 : S64;
        Word* word1 = createWord(size);
        Word* word2 = createWord(size);
        Word* word3 = createWord(size);



        setHexValue(word1, hex1);
        setHexValue(word2, hex2);
        setHexValue(word3, expected_xor);

        Word* word4 = Xor(word1, word2);

        switch(size) {
            case S32:
                MU_ASSERT("Tesitng 32 bits XOR", *word4->word32 == *word3->word32);
                break;
            case S64:
                MU_ASSERT("Tesitng 64 bits XOR", *word4->word64 == *word3->word64);
                break;
            default:
                printf("[ERROR] Invalide word size.\n");
        }

        destroyWord(word1);
        destroyWord(word2);
        destroyWord(word3);
        destroyWord(word4);



    }

}

void testXOREQ()
{
    static char*test_vectors[30][3]={
    {"00000000","00000000","00000000"},
    {"FFFFFFFF","00000000","FFFFFFFF"},
    {"12345678","87654321","95511559"},
    {"DEADBEEF","CAFEBABE","14530451"},
    {"01020304","04030201","05010105"},
    {"AAAAAAAA","55555555","FFFFFFFF"},
    {"11111111","22222222","33333333"},
    {"F0F0F0F0","0F0F0F0F","FFFFFFFF"},
    {"A1B2C3D4","1A2B3C4D","BB99FF99"},
    {"99887766","11223344","88AA4422"},
    {"ABCDEF01","10FEDCBA","BB3333BB"},
    {"13579BDF","2468ACE0","373F373F"},
    {"00FF00FF","FF00FF00","FFFFFFFF"},
    {"44556677","33221100","77777777"},
    {"9ABCDEF0","0FEDCBA9","95511559"},
    {"0000000000000000","0000000000000000","0000000000000000"},
    {"FFFFFFFFFFFFFFFF","0000000000000000","FFFFFFFFFFFFFFFF"},
    {"1111111111111111","2222222222222222","3333333333333333"},
    {"AAAAAAAAAAAAAAAA","5555555555555555","FFFFFFFFFFFFFFFF"},
    {"0102030405060708","0807060504030201","0905050101050509"},
    {"1122334455667788","8877665544332211","9955551111555599"},
    {"AABBCCDDEEFF0011","1100FFEEDDCCBBAA","BBBB33333333BBBB"},
    {"F0F0F0F0F0F0F0F0","0F0F0F0F0F0F0F0F","FFFFFFFFFFFFFFFF"},
    {"1234567812345678","8765432187654321","9551155995511559"},
    {"0011223344556677","7766554433221100","7777777777777777"},
    {"9999999999999999","8888888888888888","1111111111111111"},
    {"ABCDEF0123456789","10FEDCBA98765432","BB3333BBBB3333BB"},
    {"4444444444444444","2222222222222222","6666666666666666"},
    {"ABABABABABABABAB","CDCDCDCDCDCDCDCD","6666666666666666"},
    {"FFFFFFFFFFFFFFFF","FFFFFFFFFFFFFFFF","0000000000000000"}
    };

    int total_rows = sizeof(test_vectors) / sizeof(test_vectors[0]);

    for (int i = 0; i < total_rows; i++) {
        char *hex1 = test_vectors[i][0];
        char *hex2 = test_vectors[i][1];
        char *expected_xor = test_vectors[i][2];
        WordSizes size = i < total_rows/2 ? S32 : S64;
        Word* word1 = createWord(size);
        Word* word2 = createWord(size);
        Word* word3 = createWord(size);



        setHexValue(word1, hex1);
        setHexValue(word2, hex2);
        setHexValue(word3, expected_xor);

        xor(word1, word2);

        switch(size) {
            case S32:
                MU_ASSERT("Tesitng 32 bits XOR", *word1->word32 == *word3->word32);
                break;
            case S64:
                MU_ASSERT("Tesitng 64 bits XOR", *word1->word64 == *word3->word64);
                break;
            default:
                printf("[ERROR] Invalide word size.\n");
        }

        destroyWord(word1);
        destroyWord(word2);
        destroyWord(word3);


    }

}

int main() {
    printf("--- testing ---\n");

    testXOREQ();
    testXOR();

    printf("Runned tests : %d\n", tests_run);
    printf("Failed tests  : %d\n", tests_failed);

    return tests_failed == 0 ? 0 : 1;
}
