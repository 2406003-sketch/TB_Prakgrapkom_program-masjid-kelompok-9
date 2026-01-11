// ============================================================
// TB GRAFIKA KOMPUTER
// Pembagian Tugas:
// ARRIFA  : Mobil, jalan, lighting
// LUTHFI  : Masjid, kamera
// RUBY    : Pohon
// ============================================================

#include <GL/glut.h> // Library utama untuk fungsi windowing dan rendering grafik
#include <math.h>    // Library untuk operasi matematika (sqrt, sin, cos)

/* ================= RUBY ================= */

// Fungsi untuk menggambar model pohon tunggal
void drawTree() {
    // Bagian Batang Pohon
    glColor3f(0.50f, 0.30f, 0.10f); // Set warna coklat
    glPushMatrix();                // Menyimpan status transformasi saat ini
    glTranslatef(0.0f, 1.1f, 0.0f); // Menggeser posisi batang ke atas sedikit
    glScalef(0.7f, 2.2f, 0.7f);    // Mengubah skala kubus menjadi panjang vertikal (batang)
    glutSolidCube(1.0);            // Membuat kubus padat berukuran 1 unit
    glPopMatrix();                 // Mengembalikan status transformasi

    // Bagian Daun Bawah (Lapis 1)
    glColor3f(0.05f, 0.4f, 0.05f);  // Hijau gelap
    glPushMatrix();
    glTranslatef(0.0f, 1.5f, 0.0f); // Posisi daun di atas batang
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f); // Rotasi agar kerucut menghadap ke atas (sumbu Y)
    glutSolidCone(1.4, 1.8, 30, 30); // Parameter: radius bawah, tinggi, slice, stack
    glPopMatrix();

    // Bagian Daun Tengah (Lapis 2)
    glColor3f(0.1f, 0.5f, 0.1f);
    glPushMatrix();
    glTranslatef(0.0f, 2.3f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    glutSolidCone(1.1, 1.5, 30, 30); // Radius lebih kecil dari lapisan bawah
    glPopMatrix();

    // Bagian Daun Tengah (Lapis 3)
    glColor3f(0.15f, 0.6f, 0.15f);
    glPushMatrix();
    glTranslatef(0.0f, 2.9f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    glutSolidCone(0.8, 1.2, 30, 30);
    glPopMatrix();

    // Bagian Daun Puncak (Lapis 4)
    glColor3f(0.2f, 0.7f, 0.2f); // Hijau lebih muda
    glPushMatrix();
    glTranslatef(0.0f, 3.4f, 0.0f);
    glRotatef(-90.0f, 1.0f, 0.0f, 0.0f);
    glutSolidCone(0.5, 1.0, 30, 30);
    glPopMatrix();
}

/* ================= LUTHFI ================= */

// Variabel global untuk posisi Kamera (Eyes)
float kameraX = 20.0f;
float kameraY = 20.0f;
float kameraZ = 30.0f;

// Variabel untuk arah pandang Kamera (Look At)
float lookX = 0.0f;
float lookY = 0.0f;
float lookZ = 0.0f;

float camSpeed = 1.0f;  // Langkah pergerakan kamera saat tombol ditekan

// Pointer untuk membuat objek melengkung (seperti silinder/tabung)
GLUquadric* quad;

/* ================= LUTHFI ================= */

// Fungsi pembantu menggambar Kubus dengan parameter transformasi lengkap
void Kubus(float x, float y, float z,
           float sx, float sy, float sz)
{
    glPushMatrix();
    glTranslatef(x, y, z); // Posisi
    glScalef(sx, sy, sz);    // Skala (lebar, tinggi, panjang)
    glutSolidCube(1.0f);    // Menggunakan unit dasar 1.0
    glPopMatrix();
}

/* ================= LUTHFI ================= */

// Fungsi pembantu menggambar Bola (Sphere)
void Bola(float x, float y, float z, float r)
{
    glPushMatrix();
    glTranslatef(x, y, z);
    glutSolidSphere(r, 32, 32); // r = radius, 32 = tingkat kehalusan permukaan
    glPopMatrix();
}

/* ================= LUTHFI ================= */

// Fungsi pembantu menggambar Tiang menggunakan Cylinder
void Tiang(float x, float y, float z, float tinggi)
{
    glPushMatrix();
    glTranslatef(x, y, z);
    glRotatef(-90, 1, 0, 0); // Putar silinder agar berdiri tegak lurus sumbu Y
    // gluCylinder(quadric, radius_bawah, radius_atas, tinggi, slices, stacks)
    gluCylinder(quad, 0.25f, 0.25f, tinggi, 24, 24); 
    glPopMatrix();
}

/* ================= LUTHFI ================= */

// Fungsi utama menggambar Masjid
void masjid() {

    // Menggambar Fondasi Teras Bawah
    glColor3f(0.65f, 0.65f, 0.65f); // Warna abu-abu
    Kubus(0, 0, 0, 18, 1, 20);

    // Menggambar Teras Depan yang lebih tinggi sedikit
    glColor3f(0.75f, 0.75f, 0.75f);
    Kubus(0, 1.0f, 4.5f, 14, 0.5f, 5);

    // Menggambar Dinding Bangunan Utama
    glColor3f(0.92f, 0.90f, 0.82f); // Warna krem
    Kubus(0, 4.5f, 0, 10, 8, 10);

    // Menggambar Atap Bangunan Utama
    glColor3f(0.35f, 0.35f, 0.35f);
    Kubus(0, 8.7f, 0, 12, 0.3f, 12);

    // Menggambar 4 Tiang di Bagian Depan
    glColor3f(0.85f, 0.85f, 0.85f);
    Tiang(-4.5f, 1.5f, 6.5f, 6.5f); // Kiri luar
    Tiang(-1.5f, 1.5f, 6.5f, 6.5f); // Kiri dalam
    Tiang( 1.5f, 1.5f, 6.5f, 6.5f); // Kanan dalam
    Tiang( 4.5f, 1.5f, 6.5f, 6.5f); // Kanan luar

    // Balok penyangga di atas tiang depan
    glColor3f(0.6f, 0.6f, 0.6f);
    Kubus(0, 8.0f, 6.5f, 10, 0.4f, 0.8f);

    // Menggambar Kubah Utama
    glColor3f(0.0f, 0.45f, 0.25f); // Warna hijau masjid
    Bola(0, 9.7f, 0, 4.5f);

    // Menggambar Pintu Utama
    glColor3f(0.35f, 0.18f, 0.08f); // Warna coklat kayu
    Kubus(0, 3.0f, 5.1f, 2.5f, 4.0f, 0.2f);

    // Menggambar Simbol Bulan Sabit (kombinasi dua bola)
    glColor3f(0.95f, 0.85f, 0.4f); // Warna emas
    Bola(0.9f, 14.2f, 0.0f, 0.9f); // Bola kuning

    glColor3f(0.2f, 0.2f, 0.2f);   // Bola hitam (pemotong) untuk efek sabit
    Bola(0.7f, 14.2f, 0.0f, 1.0f);
}

/* ================= ARRIFA ================= */

// Variabel navigasi dan status mobil
float carX = 12.0f;
float carZ = 9.3f;
float carY = 0.50f; 
float carAngle = 0.0f;

float moveSpeed = 0.15f;    // Kecepatan gerak otomatis
float rotateSpeed = 5.0f;

int jalur = 0; // Menentukan stage/rute pergerakan mobil

/* ================= ARRIFA ================= */

// Fungsi pembantu menggambar kotak sederhana
void kotak(float x, float y, float z) {
    glPushMatrix();
    glScalef(x, y, z); glutSolidCube(1.0);
    glPopMatrix();
}

/* ================= ARRIFA ================= */

// Fungsi menggambar Jalan Aspal
void jalanAspal(float x, float z, float sx, float sy, float sz, float rotY) {
    glColor3f(0.28f, 0.28f, 0.30f); // Warna aspal gelap
    glPushMatrix();
        glTranslatef(x, 0.01f, z); // Posisi sedikit di atas tanah (Y=0.01) agar tidak flickering
        glScalef(sx, sy, sz);
        glRotatef(rotY, 0, 1, 0); // Orientasi jalan (lurus atau melintang)
        kotak(20, 0.02f, 4);
    glPopMatrix();
}

/* ================= ARRIFA ================= */

// Fungsi menggambar Markah Jalan (garis tengah)
void marka(float x, float z, float rotY) {
    glColor3f(1.0f, 0.75f, 0.0f); // Warna kuning marka
    glPushMatrix();
        glTranslatef(x, 0.03f, z); // Di atas aspal sedikit (Y=0.03)
        glRotatef(rotY, 0, 1, 0);
        kotak(1.2f, 0.01f, 0.15f);
    glPopMatrix();
}

/* ================= ARRIFA ================= */

// Fungsi menggambar Trotoar
void trotoar(float x, float z, float sx, float sy, float sz, float rotY) {
    glColor3f(0.65f, 0.45f, 0.45f); // Warna beton kemerahan
    glPushMatrix(); 
        glTranslatef(x, 0.02f, z); 
        glScalef(sx, sy, sz);
        glRotatef(rotY, 0, 1, 0);
        kotak(20, 0.04f, 1);
    glPopMatrix();
}

/* ================= ARRIFA ================= */

// Fungsi menggambar Median Jalan (pembatas hijau)
void median(float x, float z, float sx, float sy, float sz, float rotY) {
    glColor3f(0.45f, 0.65f, 0.35f); // Warna hijau rumput median
    glPushMatrix(); 
        glTranslatef(x, 0.02f, z); 
        glScalef(sx, sy, sz);
        glRotatef(rotY, 0, 1, 0);
        kotak(20, 0.04f, 2);
    glPopMatrix();
}

/* ================= ARRIFA ================= */

// Fungsi menggambar Rumput dasar (lantai scene)
void rumput() {
    glColor3f(0.0f, 0.3f, 0.0f); // Hijau gelap
    glPushMatrix(); 
    glTranslatef(0, -0.02f, 0); // Sedikit di bawah sumbu Y=0
    kotak(20, 0.04f, 15);
    glPopMatrix();
}

/* ================= ARRIFA ================= */

float lightScale = 1.0f; // Variabel untuk mengatur intensitas/jangkauan cahaya

// Fungsi inisialisasi lampu sorot pada tiang
void setupSpotlight(float x, float y, float z, int lightID) {
    GLenum light = GL_LIGHT0 + lightID; // Memilih ID lampu dinamis
    glEnable(light); // Mengaktifkan lampu tersebut

    GLfloat position[] = { x, y, z, 1.0f };      // Posisi sumber lampu
    GLfloat direction[] = { 0.0f, -1.0f, 0.0f }; // Arah sorot (ke bawah)
    GLfloat diffuse[] = { 1.0f, 0.9f, 0.6f, 1.0f }; // Warna cahaya (hangat)
    GLfloat ambient[] = { 0.2f, 0.2f, 0.2f, 1.0f }; // Cahaya lingkungan sekitar

    glLightfv(light, GL_POSITION, position);
    glLightfv(light, GL_SPOT_DIRECTION, direction);
    glLightfv(light, GL_DIFFUSE, diffuse);
    glLightfv(light, GL_AMBIENT, ambient);

    // Logika perhitungan sudut cahaya (cutoff)
    float baseCutoff = 45.0f * lightScale;
    if (baseCutoff > 90.0f) baseCutoff = 90.0f; // Batas sudut maksimal
    
    glLightf(light, GL_SPOT_CUTOFF, baseCutoff); // Mengatur lebar sudut sorot
    glLightf(light, GL_SPOT_EXPONENT, 10.0f);    // Konsentrasi cahaya di tengah
    
    // Attenuation untuk simulasi pelemahan cahaya berdasarkan jarak
    glLightf(light, GL_CONSTANT_ATTENUATION, 1.0f);
    glLightf(light, GL_LINEAR_ATTENUATION, 0.05f / lightScale); 
}

/* ================= ARRIFA ================= */

// Fungsi model visual Tiang Lampu Jalan
void modelTiang(){
    // Struktur Tiang Vertikal
    glColor3f(0.7f, 0.7f, 0.7f);
    glPushMatrix();
        glTranslatef(0.0f, 3.0f, 0.0f);
        glScalef(0.15f, 6.0f, 0.15f);
        glutSolidCube(1);
    glPopMatrix();

    // Lengan Tiang (Horizontal miring)
    glPushMatrix();
        glTranslatef(0.6f, 5.6f, 0.0f);
        glRotatef(-20, 0, 0, 1);
        glScalef(1.2f, 0.12f, 0.12f);
        glutSolidCube(1);
    glPopMatrix();

    // Rumah Bola Lampu
    glColor3f(1.0f, 1.0f, 0.8f);
    glPushMatrix();
        glTranslatef(1.1f, 5.3f, 0.0f);
        glutSolidSphere(0.2f, 20, 20);
    glPopMatrix();

    // Efek Berkas Cahaya Visual (Volumetric Beam) menggunakan Blending
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA);
    glDepthMask(GL_FALSE); // Agar tidak mengganggu buffer kedalaman

    glPushMatrix();
        glTranslatef(1.1f, 5.3f, 0.0f); 
        glRotatef(-90, 1, 0.2, 0); 
        glTranslatef(0.0f, 0.0f, -5.5f); 

        glColor4f(1.0f, 1.0f, 0.5f, 0.3f); // Warna kuning transparan (Alpha 0.3)
        glutSolidCone(1.8 * lightScale, 5.5, 30, 30); 
    glPopMatrix();

    glDepthMask(GL_TRUE); // Aktifkan kembali depth mask
    glDisable(GL_BLEND);
}

/* ================= ARRIFA ================= */

// Fungsi untuk meletakkan tiang lampu di posisi tertentu dalam scene
void drawTiang(float x, float z, float rotY){
    glPushMatrix();
        glTranslatef(x, 0.0f, z);
        glRotatef(rotY, 0, 1, 0);
        modelTiang();
    glPopMatrix();
}

/* ================= ARRIFA ================= */

// Fungsi menggambar Roda Mobil
void roda(float x, float y, float z) {
    glPushMatrix();
    glTranslatef(x, y, z); 
    glColor3f(0.1f, 0.1f, 0.1f); // Warna ban hitam
    glutSolidTorus(0.05, 0.15, 20, 30); // Membuat bentuk donat untuk roda
    glPopMatrix();
}

/* ================= ARRIFA ================= */

// Fungsi menggambar Body Mobil
void mobil() {
    // Body Bawah
    glColor3f(1.0f, 0.0f, 0.0f); // Warna merah
    glPushMatrix();
    glScalef(2.0f, 0.5f, 1.0f); glutSolidCube(1);
    glPopMatrix();

    // Body Atas (Kabin)
    glPushMatrix();
    glTranslatef(0.3f, 0.5f, 0); glScalef(1.0f, 0.5f, 0.8f); glutSolidCube(1);
    glPopMatrix();
}

/* ================= ARRIFA ================= */

// Fungsi dekorasi detail Mobil
void aksesoris(){
    // Lampu Depan
    glColor3f(1.0f, 1.0f, 0.6f); 
    glPushMatrix(); 
    glTranslatef(-1.05f, 0.0f, 0.25f); glutSolidSphere(0.08f, 20, 20); 
    glPopMatrix();

    glPushMatrix(); 
    glTranslatef(-1.05f, 0.0f, -0.25f); glutSolidSphere(0.08f, 20, 20); 
    glPopMatrix();
    
    // Kaca Jendela (dengan efek transparansi)
    glEnable(GL_BLEND);
    glBlendFunc(GL_SRC_ALPHA, GL_ONE_MINUS_SRC_ALPHA); 
    glColor4f(0.2f, 0.5f, 0.9f, 0.5f); // Warna biru transparan

    // Kaca Depan
    glPushMatrix(); 
    glTranslatef(-0.20f, 0.45f, 0.0f); glScalef(0.05f, 0.35f, 0.6f); glutSolidCube(1.0); 
    glPopMatrix();

    // Kaca Samping Kanan
    glPushMatrix(); 
    glTranslatef(0.30f, 0.45f, 0.38f); glScalef(0.7f, 0.35f, 0.10f); glutSolidCube(1.0); 
    glPopMatrix();

    // Kaca Samping Kiri
    glPushMatrix(); 
    glTranslatef(0.30f, 0.45f, -0.38f); glScalef(0.7f, 0.35f, 0.10f); glutSolidCube(1.0); 
    glPopMatrix();

    glDisable(GL_BLEND);
}

/* ================= ARRIFA ================= */

// Fungsi menggabungkan semua komponen mobil menjadi satu unit
void drawMobil() {
    glPushMatrix();
    glTranslatef(carX, carY, carZ);
    glRotatef(carAngle, 0, 1, 0);

    // Letak roda 4 buah
    roda(-0.8f, -0.3f,  0.45f);
    roda(-0.8f, -0.3f, -0.45f);
    roda( 0.8f, -0.3f,  0.45f);
    roda( 0.8f, -0.3f, -0.45f);

    mobil();
    aksesoris();
    glPopMatrix();
}

/* ================= ARRIFA ================= */

// Fungsi logika pergerakan mobil otomatis
void mobilOtomatis(int value) {
    switch (jalur) {
        case 0: // Tahap 1: Jalan di sisi atas (mengarah ke kiri layar)
            carAngle = 0;          // Sudut rotasi hadap +X
            carX -= moveSpeed;     // Koordinat X berkurang
            if (carX <= -11.0f)    jalur = 1; // Jika sampai pojok, belok ke jalur 1
            break;

        case 1: // Tahap 2: Menuju sisi bawah (melalui jalan samping kiri)
            carAngle = -90;        // Berputar 90 derajat
            carZ -= moveSpeed;     
            if (carZ <= -9.5f)     jalur = 2;
            break;

        case 2: // Tahap 3: Jalan di sisi bawah (mengarah ke kanan layar)
            carAngle = 180;        
            carX += moveSpeed;     
            if (carX >= 11.5f)     jalur = 3;
            break;

        case 3: // Tahap 4: Kembali ke sisi atas (melalui jalan samping kanan)
            carAngle = 90;         
            carZ += moveSpeed;     
            if (carZ >= 9.5f)      jalur = 0; // Reset ke jalur 0
            break;
    }

    glutPostRedisplay(); // Memaksa refresh tampilan tiap frame
    glutTimerFunc(16, mobilOtomatis, 0); // Re-schedule fungsi dalam 16ms (~60 FPS)
}

/* ================= ARRIFA ================= */

// Fungsi pengatur seluruh elemen lingkungan (Scene)
void scene() {
    
    drawMobil(); // Gambar mobil di posisi ter-update
    
    // Menggambar 4 sisi jalan aspal utama
    jalanAspal(0, 10.5, 1.5, 1, 1, 0);
    jalanAspal(0, -10, 1.5, 1, 1, 0);
    jalanAspal(12.5, 0, 1, 1, 0.9, 90);
    jalanAspal(-12.5, 0, 1, 1, 0.9, 90);

    // Menggambar Trotoar di tepian aspal
    trotoar(0, 8, 1, 1, 1, 0);
    trotoar(0, -8, 1, 1, 1, 0);
    trotoar(-10, 0, 1, 1, 0.85, 90);
    trotoar(10, 0, 1, 1, 0.85, 90);
    
    // Menggambar Median Jalan
    median(0, 13, 1.5, 1, 1, 0);
    median(0, -13, 1.5, 1, 1, 0);
    median(15.5, 0, 1, 1, 1.4, 90);
    median(-15.5, 0, 1, 1, 1.4, 90);
    
    // Meletakkan Tiang-tiang Lampu di sepanjang jalan
    drawTiang(0, 13, 90);
    drawTiang(8, 13, 90);
    drawTiang(-8, 13, 90);
    
    drawTiang(0, -13, -90);
    drawTiang(8, -13, -90);
    drawTiang(-8, -13, -90);
    
    drawTiang(15, 8, 180);
    drawTiang(15, 0, 180);
    drawTiang(15, -8, 180);
    
    drawTiang(-15, 8, 0);
    drawTiang(-15, 0, 0);
    drawTiang(-15, -8, 0);
    
    rumput(); // Gambar dasar hijau

    // Loop untuk menggambar garis markah kuning secara repetitif (Horizontal)
    float startx = -11.5f;
    float spacex = 3.8f; 
    int slotsx = 6;
    for (int i = 0; i <= slotsx; ++i) {
        float current_x = startx + (i * spacex);
        marka(current_x, 10.5f, 0);
        marka(current_x, -10.5f, 0); 
    }
    
    // Loop untuk menggambar garis markah kuning secara repetitif (Vertical)
    float startz = -9.5f;
    float spacez = 3.8f;
    int slotsz = 6;
    for (int i = 0; i <= slotsz; ++i) {
        float current_z = startz + (i * spacez);
        marka(12.5f, current_z, 90);   
        marka(-12.5f, current_z, 90);  
    }
}

/* ================= LUTHFI ================= */

// Fungsi menangani input keyboard (Interaktivitas Kamera)
void keyboard(unsigned char key, int x, int y) {
    // Vektor arah pandang
    float dx = lookX - kameraX;
    float dz = lookZ - kameraZ;
    float len = sqrt(dx * dx + dz * dz);

    dx /= len;  // Normalisasi vektor arah agar pergerakan stabil
    dz /= len;

    switch (key) {
    // Navigasi Kamera WASD
    case 'w': kameraX += dx * camSpeed; kameraZ += dz * camSpeed; break; // Maju
    case 's': kameraX -= dx * camSpeed; kameraZ -= dz * camSpeed; break; // Mundur
    case 'a': kameraX += dz * camSpeed; kameraZ -= dx * camSpeed; break; // Geser Kiri
    case 'd': kameraX -= dz * camSpeed; kameraZ += dx * camSpeed; break; // Geser Kanan
    case 'q': kameraY += camSpeed; break;  // Terbang naik
    case 'e': kameraY -= camSpeed; break;  // Terbang turun
    
    /* ================= ARRIFA ================= */
    // Kontrol intensitas cahaya tiang lampu
    case '=': lightScale += 0.1f; break; // Terangkan/Besarkan cahaya
    case '-': if (lightScale > 0.1f) lightScale -= 0.1f; break; // Redupkan cahaya
    case 27: exit(0);  // Tombol Escape untuk menutup program
    }
    glutPostRedisplay();  // Update tampilan tiap kali tombol ditekan
}

/* ================= DISPLAY ================= */

// Fungsi Rendering Utama
void display() {
    // Membersihkan Color Buffer dan Depth Buffer sebelum menggambar ulang
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    glMatrixMode(GL_MODELVIEW);
    glLoadIdentity(); // Reset transformasi modelview

/* ================= LUTHFI ================= */ 
    // Mengatur posisi dan arah pandang kamera secara dinamis
    gluLookAt(
        kameraX, kameraY, kameraZ,  // Di mana kamera berada
        lookX, lookY, lookZ,       // Ke mana kamera melihat
        0, 1, 0                    // Vektor Up (arah atas dunia)
    );

/* ================= ARRIFA ================= */
    glEnable(GL_LIGHT7); // Aktifkan satu lampu ambient global
    GLfloat global_ambient[] = { 0.4f, 0.3f, 0.3f, 1.0f }; // Set suasana warna sore/malam
    glLightModelfv(GL_LIGHT_MODEL_AMBIENT, global_ambient);

    // Mengaktifkan Spotlight di koordinat tiang tertentu (Light ID 0 dan 1)
    setupSpotlight(0.0f, 5.3f, 13.0f, 0); 
    setupSpotlight(8.0f, 5.3f, 13.0f, 1);
    
    scene(); // Gambar seluruh lingkungan jalan dan mobil
    
/* ================= LUTHFI ================= */
    // Meletakkan Masjid di tengah scene
    glPushMatrix();
    glTranslatef(0.0f, 0.0f, 0.0f);  
    glScalef(0.50, 0.50, 0.50); // Skala masjid diperkecil 50%
    masjid();
    glPopMatrix();

/* ================= RUBY ================= */
    // Meletakkan 6 pohon di sekitar masjid dengan posisi yang berbeda-beda
    glPushMatrix();
        glTranslatef(8.0f, 0.0f, 0.0f);
        glScalef(0.8f, 0.8f, 0.8f);
        drawTree();
    glPopMatrix();
    
    glPushMatrix();
        glTranslatef(8.0f, 0.0f, 5.0f);
        glScalef(0.8f, 0.8f, 0.8f);
        drawTree();
    glPopMatrix();
    
    glPushMatrix();
        glTranslatef(8.0f, 0.0f, -5.0f);
        glScalef(0.8f, 0.8f, 0.8f);
        drawTree();
    glPopMatrix();
    
    glPushMatrix();
        glTranslatef(-8.0f, 0.0f, 0.0f);
        glScalef(0.8f, 0.8f, 0.8f);
        drawTree();
    glPopMatrix();
    
    glPushMatrix();
        glTranslatef(-8.0f, 0.0f, 5.0f);
        glScalef(0.8f, 0.8f, 0.8f);
        drawTree();
    glPopMatrix();
    
    glPushMatrix();
        glTranslatef(-8.0f, 0.0f, -5.0f);
        glScalef(0.8f, 0.8f, 0.8f);
        drawTree();
    glPopMatrix();
    
    glutSwapBuffers(); // Menukar buffer depan dan belakang (Double Buffering)
}

// Fungsi menangani perubahan ukuran Window (Maximize/Resize)
void reshape(int w, int h) {
    if (h == 0) h = 1;
    glViewport(0, 0, w, h); // Menyesuaikan tampilan dengan ukuran jendela baru
    glMatrixMode(GL_PROJECTION);
    glLoadIdentity();
    // Mengatur perspektif kamera: FOV 60 derajat, aspek rasio, jarak pandang dekat, jauh
    gluPerspective(60, (float)w / h, 1, 1000);
    glMatrixMode(GL_MODELVIEW);
}

/* ================= INIT ================= */

// Fungsi Inisialisasi awal OpenGL
void init() {
    glEnable(GL_DEPTH_TEST);     // Aktifkan sensor kedalaman (objek belakang tidak tembus depan)
    glEnable(GL_LIGHTING);       // Aktifkan sistem pencahayaan global
    glEnable(GL_COLOR_MATERIAL); // Biarkan warna glColor tetap berfungsi saat lighting menyala
    glColorMaterial(GL_FRONT_AND_BACK, GL_AMBIENT_AND_DIFFUSE);
    
    glEnable(GL_NORMALIZE);      // Normalisasi otomatis vektor normal (penting untuk skala)
    glShadeModel(GL_SMOOTH);     // Mode pewarnaan halus (Gradasi)
    glClearColor(0.05f, 0.05f, 0.1f, 1.0f); // Warna latar belakang langit malam gelap
    
/* ================= LUTHFI ================= */    
    quad = gluNewQuadric(); // Inisialisasi memori untuk objek melengkung
}

/* ================= MAIN ================= */

// Titik masuk utama program
int main(int argc, char** argv) {
    glutInit(&argc, argv); // Inisialisasi toolkit GLUT
    // Mode tampilan: Double Buffer, Warna RGB, dan Buffer Kedalaman (Depth)
    glutInitDisplayMode(GLUT_DOUBLE | GLUT_RGB | GLUT_DEPTH);
    glutInitWindowSize(1000, 700); // Ukuran default jendela
    glutCreateWindow("Project TB Prak-Grafkom"); // Judul jendela
    
    init(); // Panggil inisialisasi awal
    
    // Mendaftarkan fungsi-fungsi callback ke sistem GLUT
    glutDisplayFunc(display);      // Untuk menggambar
    glutReshapeFunc(reshape);      // Untuk menangani resize
    glutKeyboardFunc(keyboard);    // Untuk input keyboard
    glutTimerFunc(16, mobilOtomatis, 0); // Memulai pergerakan mobil otomatis
    
    glutMainLoop(); // Memasuki loop utama program (program berjalan terus sampai di-close)
    return 0;
}