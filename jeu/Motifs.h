#pragma once

#include <vector>
#include <utility>

namespace jdv {

    // Un motif = liste de cellules vivantes {décalage ligne, décalage colonne}
    // à partir du coin haut-gauche du motif
    using Motif = std::vector<std::pair<int, int>>;

    // OO
    // OO
    const Motif BLOC = { {0,0}, {0,1}, {1,0}, {1,1} };

   const Motif CESI = {
        // C
        {0,0}, {0,1}, {0,2}, {1,0}, {2,0}, {3,0}, {4,0}, {4,1}, {4,2},
        // E
        {0,4}, {0,5}, {0,6}, {1,4}, {2,4}, {2,5}, {3,4}, {4,4}, {4,5}, {4,6},
        // S
        {0,8}, {0,9}, {0,10}, {1,8}, {2,8}, {2,9}, {2,10}, {3,10}, {4,8}, {4,9}, {4,10},
        // I
        {0,12}, {0,13}, {0,14}, {1,13}, {2,13}, {3,13}, {4,12}, {4,13}, {4,14},
    };

    // .O.
    // ..O
    // OOO
    const Motif PLANEUR = { {0,1}, {1,2}, {2,0}, {2,1}, {2,2} };

    // .OOO
    // OOO.
     // ....O..
    // ....OO.
    // OOOOOOO
    // ....OO.
    // ....O..
    const Motif FLECHE = {
        {0,4},
        {1,4}, {1,5},
        {2,0}, {2,1}, {2,2}, {2,3}, {2,4}, {2,5}, {2,6},
        {3,4}, {3,5},
        {4,4},
    };

    // .O..O
    // O....
    // O...O
    // OOOO.
    const Motif VAISSEAU = { {0,1}, {0,4}, {1,0}, {2,0}, {2,4}, {3,0}, {3,1}, {3,2}, {3,3} };

}