#ifndef BOARD_HASH_MAP_H
#define BOARD_HASH_MAP_H

#include "Location.h"
#include "Piece.h"
#include <vector>


struct Square {
	Location location;
    Piece* piece;
};


/* The keys are Location structs
 * Each bucket has a pointer to a Piece (Man or King)
 */

class BoardHashMap 
{
private:
	/* There are 8x4=32 total dark squares
	Although there are max 24 pieces I am basing it on the range
	of Locations so they are easy to locate.
	*/
	static const int NUM_SQUARES = 32;
	int num_pcs = 0;
	
	Piece* table[NUM_SQUARES];
	

	static int Hash(const Location& loc) {
	/* Index should be unique for every location.
	*  cols 0,2,4,6 ==> 0,1,2,3
	*  cols 1,3,5,7 ==> 0,1,2,3
	*  first row (=0) ==> 0—3
	*  second row (=1)==> 4—7
	*  ...and so on	
	* example: (row, col) = (3, 2) ==> index = 14
	*/
		return loc.row * 4 + loc.column / 2;
	};

	// undo hash to get location
	static Location Unhash(int i){
		int row = i / 4;
        int col = (i % 4) * 2 + (row % 2);
        return Location{row, col};
	}
	
public:
	BoardHashMap() {
		for (int i = 0; i < NUM_SQUARES; i++) {
			table[i] = nullptr;
		}
	};

	~BoardHashMap() {
	// clear gets rid of the pieces
		clear();
    };
	

	static bool isValid(const Location& loc) {
	// check if within board range (0-7) and is a dark square
        return  loc.row >= 0 && loc.row < 8 &&
                loc.column >= 0 && loc.column < 8 &&
        		(loc.row + loc.column) % 2 == 0;
    }

	Piece* get(const Location& loc) const {
		if (!isValid(loc)) 
			return nullptr;
		else
        	return table[Hash(loc)];
    }
	
	bool contains(const Location& loc) const {
		// get() checks if loc's valid
        return get(loc) != nullptr;
    }

	int size() const {
		return num_pcs;
	}


	// true if successful
	bool put(Location loc, Piece* piece) {
		if (piece == nullptr || !isValid(loc)) 
			return false;
		
	    int i = Hash(loc); // get index

        if (table[i]) { // loc occupied, fails
			return false;
		}
        table[i] = piece;
		num_pcs++;
        return true;
    }

	

	// removes from map but DOESN'T delete the actual piece
	Piece* remove(const Location& loc) {
		if (!isValid(loc))
            return nullptr;

        int i = Hash(loc);
        Piece* rmv_piece = table[i];
        if (rmv_piece) {
            table[i] = nullptr;
            num_pcs--;
        }
        return rmv_piece;
	}


	// removes and DOES delete actual pieces
	bool erase(const Location& key){
		Piece* rmv_piece = remove(key);
		if (rmv_piece){
        	delete rmv_piece; 
        	return true;
		}
		return false;
	}

	// delete all pieces from map
	void clear() {
        for (int i = 0; i < NUM_SQUARES; i++) {
            delete table[i];
            table[i] = nullptr;
        }
        num_pcs = 0;
    }


	/* For squares with pieces (table[i] != nullptr), add a square
		with the location (unhash i) and piece
	*/
	std::vector<Square> getAll() const {
		std::vector<Square> all_squares(num_pcs);
		for (int i=0; i < NUM_SQUARES; i++){
			if (table[i]) // if there is a piece there
				all_squares.push_back(Square{Unhash(i), table[i]});
		}

		return all_squares;
	}


	
};











#endif