#include <iostream>
#include <string>
#include <iomanip>

using namespace std;

// ================= STRUKTUR DATA UTAMA =================

struct MovieNode;

// Linked List ganda untuk menyimpan relasi film (Graph Universe & Genre Traversal)
struct MovieEdge {
    MovieNode* movie;
    MovieEdge* next;
    MovieEdge* prev;
};

// Node penyimpan data Film / Series di BST [cite: 8-17]
struct MovieNode {
    string nama;
    string genre;
    int eps; // 0 jika film [cite: 18]
    int season; // 0 jika film [cite: 18]
    string studio;
    float rating_sum;
    int total_rating_count;

    MovieEdge* related_movies; // Graph universe [cite: 23]
    
    MovieNode* left;
    MovieNode* right;
};

// Node untuk Hash Table Genre [cite: 30-33]
struct GenreNode {
    string nama_genre;
    MovieEdge* movies_head; // Graph relasi genre ke film [cite: 26, 28]
    GenreNode* next; // Collision handling dengan chaining [cite: 36]
};

// Helper Linked List untuk memecah string (karena tanpa vector)
struct StringNode {
    string val;
    StringNode* next;
};

// ================= VARIABEL GLOBAL =================

MovieNode* bst_root = nullptr; // Root dari BST film & series [cite: 19, 20]
const int HASH_SIZE = 11;
GenreNode* genreTable[HASH_SIZE] = {nullptr};
bool isAdmin = false; // Status role 

// ================= FUNGSI HELPER =================

// Hash function sederhana [cite: 35]
int hashFunc(string key) {
    int sum = 0;
    for (char c : key) sum += tolower(c);
    return sum % HASH_SIZE;
}

// String splitter tanpa vector
StringNode* splitString(string str, char delimiter) {
    StringNode* head = nullptr;
    StringNode* tail = nullptr;
    string temp = "";
    for (size_t i = 0; i <= str.length(); i++) {
        if (i == str.length() || str[i] == delimiter) {
            // Trim spasi
            size_t start = 0; while(start < temp.length() && temp[start] == ' ') start++;
            int end = temp.length() - 1; while(end >= 0 && temp[end] == ' ') end--;
            string clean = (start <= end) ? temp.substr(start, end - start + 1) : "";
            
            if (clean != "") {
                StringNode* newNode = new StringNode{clean, nullptr};
                if (!head) head = tail = newNode;
                else { tail->next = newNode; tail = newNode; }
            }
            temp = "";
        } else {
            temp += str[i];
        }
    }
    return head;
}

// Mendapatkan rating rata-rata [cite: 21]
float getRating(MovieNode* movie) {
    if (movie->total_rating_count == 0) return 0.0f;
    return movie->rating_sum / movie->total_rating_count;
}

// Menambahkan edge graph (Universe) 2 arah [cite: 23]
void addRelatedMovie(MovieNode* m1, MovieNode* m2) {
    MovieEdge* edge1 = new MovieEdge{m2, m1->related_movies, nullptr};
    if (m1->related_movies) m1->related_movies->prev = edge1;
    m1->related_movies = edge1;

    MovieEdge* edge2 = new MovieEdge{m1, m2->related_movies, nullptr};
    if (m2->related_movies) m2->related_movies->prev = edge2;
    m2->related_movies = edge2;
}

// ================= OPERASI BST =================

MovieNode* insertBST(MovieNode* root, MovieNode* newNode) {
    if (!root) return newNode;
    // Sorting berdasarkan nama film [cite: 19]
    if (newNode->nama < root->nama) 
        root->left = insertBST(root->left, newNode);
    else if (newNode->nama > root->nama) 
        root->right = insertBST(root->right, newNode);
    return root;
}

MovieNode* searchBST(MovieNode* root, string nama) {
    if (!root || root->nama == nama) return root;
    if (nama < root->nama) return searchBST(root->left, nama);
    return searchBST(root->right, nama);
}

// ================= OPERASI HASH TABLE & GENRE =================

// Menginisialisasi genre statis ke dalam Hash Table [cite: 89]
void initGenres() {
    string default_genres[] = {"Action", "Drama", "Fiction", "Comedy", "Animated"}; // [cite: 91-95]
    for (int i = 0; i < 5; i++) {
        int idx = hashFunc(default_genres[i]);
        GenreNode* newNode = new GenreNode{default_genres[i], nullptr, genreTable[idx]};
        genreTable[idx] = newNode;
    }
}

GenreNode* getGenre(string nama_genre) {
    int idx = hashFunc(nama_genre);
    GenreNode* curr = genreTable[idx];
    while (curr) {
        // Pengecekan case-insensitive sederhana
        if (curr->nama_genre == nama_genre) return curr;
        curr = curr->next;
    }
    return nullptr;
}

// Menghubungkan film ke genre (1 arah dari genre ke film) [cite: 26]
void linkMovieToGenre(GenreNode* genre, MovieNode* movie) {
    MovieEdge* newEdge = new MovieEdge{movie, genre->movies_head, nullptr};
    if (genre->movies_head) genre->movies_head->prev = newEdge;
    genre->movies_head = newEdge;
}

// ================= FITUR APLIKASI =================

void rateMovie(MovieNode* movie) {
    cout << "==== Rate " << movie->nama << " ====\n";
    cout << "Rating: ";
    float rate;
    cin >> rate;
    movie->rating_sum += rate;
    movie->total_rating_count++;
    cout << "Rating terbaru: " << fixed << setprecision(1) << getRating(movie) << "\n"; // [cite: 114]
}

void printMovieDetails(MovieNode* movie) {
    cout << "\n" << movie->nama << "\n";
    cout << "Genre: " << movie->genre << "\n";
    if (movie->eps == 0 && movie->season == 0) {
        cout << "Jumlah ep: -\nJumlah season: -\n"; // [cite: 134, 135]
    } else {
        cout << "Jumlah ep: " << movie->eps << "\nJumlah season: " << movie->season << "\n";
    }
    
    cout << "Film yang terkait:\n";
    MovieEdge* currRel = movie->related_movies;
    if (!currRel) cout << "- (Tidak ada)\n";
    while (currRel) {
        cout << "- " << currRel->movie->nama << "\n"; // [cite: 104-108]
        currRel = currRel->next;
    }
    cout << "Studio: " << movie->studio << "\n";
    cout << "Rating: " << fixed << setprecision(1) << getRating(movie) << "\n";
}

void viewGenre() {
    cout << "==== Pilih Genre ====\n1. Action\n2. Drama\n3. Fiction\n4. Comedy\n5. Animated\nPilih: "; // [cite: 90-96]
    int pil; cin >> pil; cin.ignore();
    string selected = "";
    if (pil==1) selected = "Action"; else if (pil==2) selected = "Drama";
    else if (pil==3) selected = "Fiction"; else if (pil==4) selected = "Comedy";
    else if (pil==5) selected = "Animated";
    
    GenreNode* genreNode = getGenre(selected);
    if (!genreNode || !genreNode->movies_head) {
        cout << "Belum ada film di genre ini.\n"; return;
    }

    MovieEdge* curr = genreNode->movies_head;
    while (curr) {
        cout << "\n==== Genre " << selected << " ===="; // [cite: 98]
        printMovieDetails(curr->movie);
        cout << "[N]ext, [P]revious, [C]lose, [R]ate\nPilih: "; // [cite: 111]
        char aksi; cin >> aksi;
        aksi = toupper(aksi);
        
        if (aksi == 'N') {
            if (curr->next) curr = curr->next;
            else cout << "Sudah di akhir daftar.\n";
        } else if (aksi == 'P') {
            if (curr->prev) curr = curr->prev;
            else cout << "Sudah di awal daftar.\n";
        } else if (aksi == 'R') {
            rateMovie(curr->movie);
        } else if (aksi == 'C') {
            break;
        }
    }
}

void searchFilm() {
    cout << "==== Search Film / Series ====\nNama: "; // [cite: 130, 131]
    string nama; getline(cin, nama);
    MovieNode* res = searchBST(bst_root, nama); // [cite: 129]
    if (res) {
        printMovieDetails(res);
        cout << "[C]lose, [R]ate\nPilih: "; // [cite: 144]
        char aksi; cin >> aksi;
        if (toupper(aksi) == 'R') rateMovie(res);
    } else {
        cout << "Film tidak ditemukan!\n";
    }
}

// In-order traversal rekursif
void printAllBST(MovieNode* root, bool isSeries, int& counter) {
    if (!root) return;
    printAllBST(root->left, isSeries, counter);
    
    bool isCurrentSeries = (root->eps > 0 || root->season > 0);
    if (isSeries == isCurrentSeries) {
        cout << counter++ << ". " << root->nama << " | " << fixed << setprecision(1) << getRating(root) << "\n"; // [cite: 120-123]
    }
    
    printAllBST(root->right, isSeries, counter);
}

void viewAll(bool isSeries) {
    cout << (isSeries ? "==== Semua Series ====\n" : "==== Semua Film ====\n"); // [cite: 116, 119]
    int counter = 1;
    printAllBST(bst_root, isSeries, counter);
    if (counter == 1) { cout << "Data kosong.\n"; return; }
    
    cout << "[C]lose, [R]ate\nPilih: "; // [cite: 124]
    char aksi; cin >> aksi; cin.ignore();
    if (toupper(aksi) == 'R') {
        cout << "Pilih nama film yang ingin dirate: ";
        string n; getline(cin, n);
        MovieNode* target = searchBST(bst_root, n);
        if (target) rateMovie(target);
        else cout << "Tidak ditemukan.\n";
    }
}

void tambahData() {
    cout << "==== Tambah Film / Series ====\n"; // [cite: 58]
    string nama, genre_input, related_input, studio;
    int eps, season;

    cout << "Nama: "; getline(cin, nama);
    if (searchBST(bst_root, nama)) {
        cout << nama << " sudah terdaftar di database...\n"; // [cite: 83]
        return; // Mengembalikan ke menu utama jika sudah terdaftar [cite: 87]
    }

    cout << "Genre: "; getline(cin, genre_input);
    cout << "Jumlah Episode: "; cin >> eps;
    cout << "Jumlah Season: "; cin >> season; cin.ignore();
    cout << "Film terkait (dipisah dengan ,): "; getline(cin, related_input);
    cout << "Studio: "; getline(cin, studio);

    // Validasi Genre [cite: 85]
    StringNode* gNode = splitString(genre_input, ',');
    string valid_genres = "";
    bool valid = false;
    while (gNode) {
        if (getGenre(gNode->val)) {
            valid = true;
            if (valid_genres != "") valid_genres += ", ";
            valid_genres += gNode->val;
        } else {
            cout << "Genre " << gNode->val << " tidak terdaftar\n"; // [cite: 73]
        }
        gNode = gNode->next;
    }

    if (!valid) {
        cout << "Film ditolak, tidak ada genre yang valid.\n"; // [cite: 85]
        return;
    }

    // Validasi Graph / Relasi Universe [cite: 84]
    StringNode* rNode = splitString(related_input, ',');
    StringNode* validRelated = nullptr; 
    StringNode* vrTail = nullptr;
    while (rNode) {
        if (!searchBST(bst_root, rNode->val)) {
            cout << "Film " << rNode->val << " tidak dapat ditemukan\n"; // [cite: 64, 65]
        } else {
            StringNode* nNode = new StringNode{rNode->val, nullptr};
            if(!validRelated) validRelated = vrTail = nNode;
            else { vrTail->next = nNode; vrTail = nNode; }
        }
        rNode = rNode->next;
    }

    // Buat Node dan masukkan ke BST
    MovieNode* newMovie = new MovieNode{nama, valid_genres, eps, season, studio, 0.0f, 0, nullptr, nullptr, nullptr};
    bst_root = insertBST(bst_root, newMovie);

    // Hubungkan edge untuk Graph Universe [cite: 23]
    while (validRelated) {
        MovieNode* relatedMv = searchBST(bst_root, validRelated->val);
        if (relatedMv) addRelatedMovie(newMovie, relatedMv);
        validRelated = validRelated->next;
    }

    // Masukkan ke Hash Table Genre yang valid [cite: 86]
    gNode = splitString(valid_genres, ',');
    while (gNode) {
        GenreNode* gn = getGenre(gNode->val);
        if (gn) linkMovieToGenre(gn, newMovie);
        gNode = gNode->next;
    }
    
    cout << "Berhasil ditambahkan!\n";
}

// ================= MAIN LOOP =================

int main() {
    initGenres();
    string pil;
    
    while (true) {
        if (isAdmin) cout << "\n==== Wordboxd Admin ====\n";
        else cout << "\n==== Wordboxd ====\n";
        
        cout << "1. Genre\n2. Search Film / Series\n3. Semua Film\n4. Semua Series\n";
        if (isAdmin) cout << "5. Tambah Film / Series\n";
        
        // Tambahan opsi keluar
        cout << "6. Keluar\n"; 
        
        cout << "Pilihan: ";
        
        getline(cin, pil);
        
        if (pil == "0" && !isAdmin) {
            cout << "Passphrase: ";
            string pass; getline(cin, pass);
            if (pass == "akuadmin727") isAdmin = true;
            else cout << "Passphrase salah!\n";
        } 
        else if (pil == "1") viewGenre();
        else if (pil == "2") searchFilm();
        else if (pil == "3") viewAll(false);
        else if (pil == "4") viewAll(true);
        else if (pil == "5" && isAdmin) tambahData();
        
        // Tambahan logika untuk keluar dari loop
        else if (pil == "6") {
            cout << "Keluar dari Wordboxd. Sampai jumpa!\n";
            break; 
        }
        else {
            cout << "Pilihan tidak valid.\n";
        }
    }
    return 0;
}