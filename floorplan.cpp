#include <fstream>
#include <iostream>
#include <sstream>
#include <vector>
#include <cstring>
#include "avlbst.h"
#include <map>

using namespace std;



struct Rectangle
{
    int ID;
    int length;
    int height;
};

// Typedefs for you input and output map. Start with
// std::map but once the backtracking search algorithm is working
// try to use your AVL-tree map implementation by changing these
// typedef's
// typedef std::map<int, Rectangle> InputMapType;
typedef AVLTree<int, Rectangle> InputMapType;

// typedef std::map<int, std::pair<int, int> > OutputMapType;
typedef AVLTree<int, std::pair<int, int> > OutputMapType;

// Allowed global variables: the dimensions of the grid
int n; // X-dim size
int m; // Y-dim size

// No other global variables are allowed

// A dummy operator << for Rectangles so the BST and AVL BST will
// compile with their printRoot() implementations
std::ostream& operator<<(std::ostream& os, const Rectangle& r)
{
    os << r.ID;
    return os;
}

// A dummy operator << for pairs so the BST and AVL BST will
// compile with their printRoot() implementations
template <typename T, typename U>
std::ostream& operator<<(std::ostream& os, const std::pair<T,U>& p)
{
    os << p.first << "," << p.second;
    return os;
}



void printSolution(std::ostream& os, InputMapType& input, OutputMapType& output)
{
    for (OutputMapType::iterator it = static_cast<OutputMapType::iterator>(output.begin()); it != output.end(); ++it)
    {
        InputMapType::iterator rbit = static_cast<InputMapType::iterator>(input.find(it->first));
        os << it->first << " "; // id?
        os << it->second.first << " "; // x?
        os << it->second.second << " "; // y?
        os << rbit->second.length << " "; //l?
        os << rbit->second.height << endl; //h
    }
}

// Changes the grid entries to their opposite values for the
// rectangle r starting at x1,y1
void flip(int x1, int y1, const Rectangle& r, vector<vector<bool> >& grid)
{
    for (int x = x1; x < x1+r.length; x++)
    {
        for (int y = y1; y < y1+r.height; y++) grid[x][y] = !grid[x][y];
    }
}


bool isValidPlacement(vector<vector<bool>>& grid, Rectangle& rect, int x, int y);

// TODO: Write your backtracking search function here

bool solve(vector<vector<bool>>& grid, InputMapType::iterator it, OutputMapType& output, InputMapType& input)
{
    // base case: if all rectangles placed
    if (it == static_cast<InputMapType::iterator>(input.end()))
    {
        return true;
    }
    Rectangle rect = it->second; // get rectangle from this iterator


    // try every possible x,y position
    for (size_t i = 0; i < grid.size(); i++)
    {
        for (size_t j = 0; j < grid[i].size(); j++)
        {
            // check if normal orientation works
            if (isValidPlacement(grid, rect, i, j))
            {
                // if we can place a rect here
                flip(i, j, rect, grid);
                output.insert(std::make_pair(rect.ID, std::make_pair(i, j))); // add to soln (coordinates)
                // output.print();
                BinarySearchTree<int, Rectangle>::iterator it2 = it; // duplicate iterator 
                ++it2;
                if (solve(grid, it2, output, input))
                {
                    // input[rect.ID] = rect;
                    input.insert(std::make_pair(rect.ID, rect)); // update dimensions
                    // input.print();
                    return true;
                }
                else
                {
                    // undo placement (backtrack)
                    flip(i, j, rect, grid);
                    output.remove(rect.ID); 
                }

            }
            

            // try other orientation
            // std::swap(rect.length, rect.height);
            int temp = rect.length;
            rect.length = rect.height;
            rect.height = temp;
            if (isValidPlacement(grid, rect, i, j))
            {
                flip(i, j, rect, grid);
                output.insert(std::make_pair(rect.ID, std::make_pair(i, j))); 
                // output.print();

                // recurse (place next rectangle)
                InputMapType::iterator it2 = it; // duplicate iterator 
                ++it2;
                if (solve(grid, it2, output, input))
                {
                    input.insert(std::make_pair(rect.ID, rect));
                    // input.print();
                    // input[rect.ID] = rect;
                    return true;
                }
                else
                {
                    // undo placement (backtrack)
                    flip(i, j, rect, grid);
                    output.remove(rect.ID); 
                    temp = rect.length;
                    rect.length = rect.height;
                    rect.height = temp;

                }

            } 
            // restore old orientation
            std::swap(rect.length, rect.height);

        }
    }
    // if we reached here that means no orientation works
    return false;


}



void printBoard(vector<vector<bool>>& grid)
{
    cout << "r: " << grid.size() << endl;
    cout << "c: " << grid[0].size() << endl;
    
    for (size_t r = 0; r < grid.size(); r++)
    {
        for (size_t c= 0; c < grid[r].size(); c++)
        {
            cout << grid[r][c] << " ";
        }
         cout << endl;
    }
}

// not used in floorplan -- was used when i was implementing map and testing
void printPieces(InputMapType& input)
{
    for (InputMapType::iterator it = input.begin(); it != input.end(); ++it)
    {
        cout << it->first << " "; // id?
        cout << it->second.length << " "; // x?
        cout << it->second.height << " "; // x?
        cout << endl;
    }
}

// check if placing rect at pos x,y is valid
bool isValidPlacement(vector<vector<bool>>& grid, Rectangle& rect, int x, int y)
{
    // first check if we fall off the board
    if ((x+rect.length > n) || (y+rect.height > m)) return false;

    for (int i=x; i < x+ rect.length; i++)
    {
        for (int j=y; j < y+rect.height; j++)
        {

            if (grid[i][j]) return false; // something is there
            // grid[i][j] = 1;
        }
    }
    return true;
}




int main(int argc, char *argv[])
{
    if (argc < 3) {
        cout << "please specify an input and output file";
        return 0;
    }
    ifstream ifile(argv[1]);
    if (!ifile) {
        cout << "error: could not find the file " << argv[1] << endl;
        return 1;  
    }
    
    stringstream ss;
    string line;
    ofstream ofile(argv[2]);
    int x;
    getline(ifile, line);
    ss << line;
    ss >> n;
    ss >> m;
    ss >> x;

    InputMapType input;
    OutputMapType output;
    for (int i = 0; i < x; i++) {
        getline(ifile, line);
        stringstream ss2(line);
        Rectangle r;
        ss2 >> r.ID;
        ss2 >> r.length;
        ss2 >> r.height;
        input.insert(std::make_pair(r.ID, r)); // updates or adds
        // InputMapType::iterator test = input.find(r.ID);
        // static_cast<AVLNode<int, Rectangle>*>(input.internalFind(r.ID))
        // input.print();
        // input[r.ID] = r;
    }
    ifile.close();
    vector<vector<bool> > grid;

    for (int i = 0; i < n; i++)
    {
        grid.push_back(vector<bool>(m, false));
    }
    InputMapType::iterator it = static_cast<InputMapType::iterator>(input.begin());
    bool solution_exists = false;

    // TODO:  Call your backtracking search function here
    solution_exists = solve(grid, it, output, input);
    printSolution(cout, input, output);




    if (!solution_exists) {
        ofile << "No solution found.";
    }
    else {
        printSolution(ofile, input, output);
    }
    ofile.close();
    return 0;
}