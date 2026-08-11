// #include <stdio.h>
#include "types.h"
#include "word.h"

int main() {
    Word* word = createWord(S32);
    // setHexValue(word, "0A120F2A");

    // printWordHexa(word);



    destroyWord(word);
    return 0;
}
