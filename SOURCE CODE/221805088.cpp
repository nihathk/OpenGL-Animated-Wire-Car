#include <windows.h>
#include <math.h>
#include <iostream>
// Grafik iþlemleri için GLUT kütüphanesi
#define GLUT_DISABLE_ATEXIT_HACK 
#include <GL/glut.h>

// Genel deðiþkenler
int window1, window2; // Pencere kimlik numaralarý
int screenWidth = 500; // Ekran geniþliði
int screenHeight = 500; // Ekran yüksekliði

// Birinci pencere kamera ayarlarý
float sphi = 0.0, stheta = 0.0; // Kamera dönüþ açýlarý
float sdepth = -15; // Kamera derinliði zoom
float sx = 0, sy = 0; // Kamera yatay dikey kaydýrma
bool mouse_left_click, mouse_right_click; // Fare tuþ durumlarý
int mouseX, mouseY; // Fare koordinatlarý

// Ýkinci pencere kamera ayarlarý
float cam2X = 10.0, cam2Y = 10.0, cam2Z = 10.0; // Sabit kamera pozisyonu

// Araba animasyon deðiþkenleri
float frontWheelAngle = 0.0f; // Ön tekerlek dönüþ açýsý
float wheelSpin = 0.0f; // Tekerlek yuvarlanma açýsý

// Malzeme ve renk ayarlarý
// Metal veya plastik yüzey görünümü
void setMaterial(float r, float g, float b, float shininess) {
    // Ortam ýþýðý yansýmasý
    float mat_ambient[] = { r * 0.2f, g * 0.2f, b * 0.2f, 1.0f };
    // Daðýnýk ýþýk yansýmasý ana renk
    float mat_diffuse[] = { r, g, b, 1.0f };
    // Parlak ýþýk yansýmasý beyaz
    float mat_specular[] = { 1.0f, 1.0f, 1.0f, 1.0f };
    // Parlaklýk þiddeti
    float mat_shininess[] = { shininess };

    // Materyal özelliklerinin atanmasý
    glMaterialfv(GL_FRONT, GL_AMBIENT, mat_ambient);
    glMaterialfv(GL_FRONT, GL_DIFFUSE, mat_diffuse);
    glMaterialfv(GL_FRONT, GL_SPECULAR, mat_specular);
    glMaterialfv(GL_FRONT, GL_SHININESS, mat_shininess);
}

// Tekerlek çizimi
void drawTire() {
    glPushMatrix(); // Matris yýðýnýna ekleme
    glRotatef(90, 0, 1, 0); // Dikey konuma döndürme
    setMaterial(0.0, 0.0, 0.0, 10.0); // Siyah lastik rengi ayarý
    glutSolidTorus(0.2, 0.5, 10, 20); // Ýçi dolu simit þekli çizimi
    glPopMatrix(); // Matris yýðýnýndan çýkarma
}

// Aks demiri çizimi
void drawAxle() {
    glPushMatrix(); // Matris yýðýnýna ekleme
    setMaterial(0.3, 0.3, 0.3, 20.0); // Koyu gri renk
    glScalef(3.0, 0.1, 0.1); // Küpü uzatarak çubuk yapma
    glutSolidCube(1.0); // Küp çizimi
    glPopMatrix(); // Matris yýðýnýndan çýkarma
}

// Direksiyon sistemi çizimi
void drawSteeringSystem() {
    glPushMatrix(); // Ana sistem matrisi kaydý

    // Þaft ve ön aks kesiþim noktasý konumu
    glTranslatef(0.0, -0.5, -1.5);

    // Sürücü yönüne eðim
    glRotatef(20, 1, 0, 0);

    // Direksiyon mili çizimi
    glPushMatrix(); // Mil matrisi
    // Dönme noktasýndan yukarý uzatma
    glTranslatef(0.0, 0.75, 0.0);
    setMaterial(0.3, 0.3, 0.3, 20.0); // Koyu gri renk
    glScalef(0.1, 1.5, 0.1); // Ýnceltme ve uzatma
    glutSolidCube(1.0); // Mil çizimi
    glPopMatrix(); // Mil matrisi geri yükleme

    // Direksiyon simidi çizimi
    // Mil ve simit birleþim konumu
    glTranslatef(0.0, 1.45, 0.0);
    glRotatef(90, 1, 0, 0); // Yatay konuma getirme
    setMaterial(0.0, 0.3, 0.9, 20.0); // Lacivert renk

    // Simit çizimi
    glutSolidTorus(0.05, 0.3, 10, 20);

    glPopMatrix(); // Ana sistem matrisi geri yükleme
}

// Þaft demiri çizimi
void drawShaft() {
    glPushMatrix(); // Matris kaydý
    setMaterial(0.3, 0.3, 0.3, 20.0); // Koyu gri renk
    glTranslatef(0.0, -0.5, 0.0); // Alt kýsma taþýma
    // Gövde ile eþit boy
    glScalef(0.2, 0.2, 3.0);
    glutSolidCube(1.0); // Þaft çizimi
    glPopMatrix(); // Matris geri yükleme
}

// Arabanýn tüm parçalarýný birleþtirme
// Hiyerarþik modelleme yapýsý
void drawCar() {
    glPushMatrix(); // Araba ana matrisi kaydý

    // Gövde çizimi
    setMaterial(0.9, 0.5, 0.2, 100.0); // Turuncu renk
    glPushMatrix(); // Gövde matrisi kaydý
    glScalef(2.0, 1.0, 3.0); // Dikdörtgen prizma þekli
    glutSolidCube(1.0); // Gövde çizimi
    glPopMatrix(); // Gövde matrisi geri yükleme

    // Diðer parçalarýn eklenmesi
    drawSteeringSystem(); // Direksiyon sistemi çaðýrma
    drawShaft(); // Þaft çaðýrma

    // Arka takým çizimi
    glPushMatrix(); // Arka takým matrisi
    glTranslatef(0.0, -0.5, 1.5); // Arkaya taþýma
    drawAxle(); // Aks çizimi

    // Sað arka tekerlek
    glPushMatrix();
    glTranslatef(1.5, 0.0, 0.0); // Saða taþýma
    glRotatef(wheelSpin, 1, 0, 0); // Dönme animasyonu
    drawTire(); // Tekerlek çizimi
    glPopMatrix();

    // Sol arka tekerlek
    glPushMatrix();
    glTranslatef(-1.5, 0.0, 0.0); // Sola taþýma
    glRotatef(wheelSpin, 1, 0, 0); // Dönme animasyonu
    drawTire(); // Tekerlek çizimi
    glPopMatrix();
    glPopMatrix(); // Arka takým bitiþi

    // Ön takým çizimi
    glPushMatrix(); // Ön takým matrisi
    glTranslatef(0.0, -0.5, -1.5); // Öne taþýma
    drawAxle(); // Aks çizimi

    // Sað ön tekerlek
    glPushMatrix();
    glTranslatef(1.5, 0.0, 0.0); // Saða taþýma
    // Direksiyon hareketi
    glRotatef(frontWheelAngle, 0, 1, 0);
    glRotatef(wheelSpin, 1, 0, 0); // Dönme animasyonu
    drawTire(); // Tekerlek çizimi
    glPopMatrix();

    // Sol ön tekerlek
    glPushMatrix();
    glTranslatef(-1.5, 0.0, 0.0); // Sola taþýma
    // Direksiyon hareketi
    glRotatef(frontWheelAngle, 0, 1, 0);
    glRotatef(wheelSpin, 1, 0, 0); // Dönme animasyonu
    drawTire(); // Tekerlek çizimi
    glPopMatrix();
    glPopMatrix(); // Ön takým bitiþi

    glPopMatrix(); // Araba ana matrisi geri yükleme
}

// Iþýklandýrma ve sis ayarlarý
// Bonus özelliklerin tanýmlanmasý
void setupLightingAndFog() {
    // Iþýklandýrma aktivasyonu
    glEnable(GL_LIGHTING);
    glEnable(GL_LIGHT0);
    // Derinlik testi aktivasyonu
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_NORMALIZE); // Vektör normalizasyonu

    // Iþýk pozisyonu ve rengi
    GLfloat light_position[] = { 10.0, 20.0, 10.0, 1.0 };
    GLfloat white_light[] = { 1.0, 1.0, 1.0, 1.0 };
    // Iþýk parametrelerinin gönderilmesi
    glLightfv(GL_LIGHT0, GL_POSITION, light_position);
    glLightfv(GL_LIGHT0, GL_DIFFUSE, white_light);
    glLightfv(GL_LIGHT0, GL_SPECULAR, white_light);

    // Sis efekti aktivasyonu
    glEnable(GL_FOG);
    GLfloat fogColor[] = { 0.5f, 0.5f, 0.5f, 1.0f }; // Sis rengi
    glFogfv(GL_FOG_COLOR, fogColor);
    glFogi(GL_FOG_MODE, GL_EXP2); // Sis yoðunluk formülü
    glFogf(GL_FOG_DENSITY, 0.03f); // Sis yoðunluk deðeri
    glHint(GL_FOG_HINT, GL_NICEST); // Görüntü kalitesi tercihi
    glClearColor(0.5f, 0.5f, 0.5f, 1.0f); // Arka plan rengi
}

// Birinci pencere görüntüleme
void display1() {
    glutSetWindow(window1); // Pencere seçimi
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); // Ekran temizleme
    glLoadIdentity(); // Matris sýfýrlama

    // Kamera kontrolü
    glTranslatef(sx, sy, sdepth); // Yakýnlaþtýrma kaydýrma
    glRotatef(-stheta, 1.0, 0.0, 0.0); // Dikey dönüþ
    glRotatef(sphi, 0.0, 1.0, 0.0); // Yatay dönüþ

    drawCar(); // Araba çizim fonksiyonu
    glutSwapBuffers(); // Tampon takasý
}

// Ýkinci pencere görüntüleme
// Bonus menü kontrollü pencere
void display2() {
    glutSetWindow(window2); // Pencere seçimi
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT); // Ekran temizleme
    glLoadIdentity(); // Matris sýfýrlama

    // Sabit bakýþ açýsý ayarý
    gluLookAt(cam2X, cam2Y, cam2Z, 0.0, 0.0, 0.0, 0.0, 1.0, 0.0);

    drawCar(); // Araba çizim fonksiyonu
    glutSwapBuffers(); // Tampon takasý
}

// Sað týk menüsü
// Bonus farklý bakýþ açýlarý seçimi
void menu(int id) {
    switch (id) {
    case 1: // Üstten bakýþ
        cam2X = 0.1; cam2Y = 20.0; cam2Z = 0.0;
        break;
    case 2: // Soldan bakýþ
        cam2X = -20.0; cam2Y = 0.0; cam2Z = 0.0;
        break;
    case 3: // Saðdan bakýþ
        cam2X = 20.0; cam2Y = 0.0; cam2Z = 0.0;
        break;
    case 4: // Önden bakýþ
        cam2X = 0.0; cam2Y = 0.0; cam2Z = -20.0;
        break;
    }
    glutPostRedisplay(); // Ekran yenileme isteði
}

// Animasyon döngüsü
void myIdle(int frame) {
    // Ýleri gitme efekti için negatif yön
    wheelSpin -= 5.0f;
    if (wheelSpin < -360) wheelSpin += 360; // Derece kontrolü

    // Her iki pencere için yenileme isteði
    glutSetWindow(window1);
    glutPostRedisplay();

    glutSetWindow(window2);
    glutPostRedisplay();

    // Zamanlayýcý altmýþ FPS
    glutTimerFunc(16, myIdle, 0);
}

// Klavye kontrolü
void keyboard(unsigned char key, int x, int y) {
    if (key == 27) exit(0); // Çýkýþ

    // A tuþu sola dönüþ
    if (key == 'a' || key == 'A') {
        frontWheelAngle += 5.0;
        if (frontWheelAngle > 45) frontWheelAngle = 45; // Açý sýnýrlama
    }
    // S tuþu saða dönüþ
    if (key == 's' || key == 'S') {
        frontWheelAngle -= 5.0;
        if (frontWheelAngle < -45) frontWheelAngle = -45; // Açý sýnýrlama
    }
}

// Pencere boyutlandýrma
void reshape(int w, int h) {
    glViewport(0, 0, w, h); // Görüntü alaný ayarý
    glMatrixMode(GL_PROJECTION); // Projeksiyon matrisine geçiþ
    glLoadIdentity(); // Sýfýrlama
    gluPerspective(60.0f, (float)w / h, 1.0, 100.0); // Perspektif ayarý
    glMatrixMode(GL_MODELVIEW); // Model görünüm matrisine dönüþ
}

// Fare týklama kontrolü
void mouse(int button, int state, int x, int y) {
    mouseX = x; mouseY = y; // Koordinat kaydý
    // Tuþ durumlarýnýn kontrolü
    mouse_left_click = ((button == GLUT_LEFT_BUTTON) && (state == GLUT_DOWN));
    mouse_right_click = ((button == GLUT_RIGHT_BUTTON) && (state == GLUT_DOWN));
}

// Fare hareket kontrolü
void motion(int x, int y) {
    // Sol tuþ döndürme iþlemi
    if (mouse_left_click) {
        sphi += (float)(x - mouseX) / 4.0;
        stheta += (float)(mouseY - y) / 4.0;
    }
    // Sað tuþ yakýnlaþtýrma iþlemi zoom
    if (mouse_right_click) {
        sdepth += (float)(y - mouseY) * 0.1;
    }
    mouseX = x; mouseY = y; // Koordinat güncelleme
    glutPostRedisplay(); // Ekran yenileme
}

// Ana program
int main(int argc, char** argv) {
    glutInit(&argc, argv); // GLUT baþlatma
    // Görüntü modu renk çift tampon derinlik
    glutInitDisplayMode(GLUT_RGB | GLUT_DOUBLE | GLUT_DEPTH);

    // Birinci pencere oluþturma
    glutInitWindowSize(screenWidth, screenHeight); // Boyut ayarý
    glutInitWindowPosition(50, 50); // Konum ayarý
    window1 = glutCreateWindow("Ana Pencere"); // Pencere oluþturma
    setupLightingAndFog(); // Iþýklandýrma ayarlarý
    glutDisplayFunc(display1); // Çizim fonksiyonu atama
    glutReshapeFunc(reshape); // Boyutlandýrma fonksiyonu
    glutKeyboardFunc(keyboard); // Klavye fonksiyonu
    glutMouseFunc(mouse); // Fare týklama fonksiyonu
    glutMotionFunc(motion); // Fare hareket fonksiyonu

    // Ýkinci pencere oluþturma bonus
    glutInitWindowSize(screenWidth, screenHeight);
    glutInitWindowPosition(600, 50);
    window2 = glutCreateWindow("Bonus Pencere");
    setupLightingAndFog();
    glutDisplayFunc(display2);
    glutReshapeFunc(reshape);

    // Sað týk menüsü oluþturma
    glutCreateMenu(menu);
    glutAddMenuEntry("Üstten Görünüm", 1);
    glutAddMenuEntry("Soldan Görünüm", 2);
    glutAddMenuEntry("Saðdan Görünüm", 3);
    glutAddMenuEntry("Önden Görünüm", 4);
    glutAttachMenu(GLUT_RIGHT_BUTTON); // Menü baðlantýsý

    // Animasyon baþlatma
    glutTimerFunc(16, myIdle, 0);

    glutMainLoop(); // Sonsuz döngü
    return 0;
}