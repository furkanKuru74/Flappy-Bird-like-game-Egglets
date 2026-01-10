#include "raylib.h"
#include <stdio.h>
#include <stdbool.h>

#define PENCERE_GENISLIK 800
#define PENCERE_YUKSEKLIK 450
#define YERCEKIMI 900.0f

#define MAX_BORU_SAYISI 5
#define BORU_RENGI BLACK
#define BORU_GENISLIGI (7 * PENCERE_GENISLIK/80)
#define BORU_YUKSEKLIK (PENCERE_YUKSEKLIK/2)

#define TAVUK_SPAWN_X (PENCERE_GENISLIK / 8)
#define TAVUK_YUKSEKLIK (6 * PENCERE_GENISLIK / 80)
#define TAVUK_BASLATMA_Y (5 * PENCERE_YUKSEKLIK / 6 - TAVUK_YUKSEKLIK)
#define TAVUK_GENISLIK (6 * PENCERE_GENISLIK / 80)


#define TOPRAK_YUKSEKLIK (PENCERE_YUKSEKLIK/6)
#define TOPRAK_Y (5*PENCERE_YUKSEKLIK/6)
#define TOPRAK_X 0
#define TOPRAK_GENISLIK (PENCERE_GENISLIK)

#define CIM_Y (5*PENCERE_YUKSEKLIK/6)
#define CIM_X 0
#define CIM_GENISLIK (PENCERE_GENISLIK)
#define CIM_YUKSEKLIK (TOPRAK_YUKSEKLIK/4)

#define YATAY_BORU_HIZI 4.0f

#define MAX_YUMURTA_SAYISI MAX_BORU_SAYISI
#define YUMURTA_YARI_CAP 20

typedef struct
{
    int skor;
    int deneme;
    float duseyHiz;
    size_t kontrol;
    Rectangle tavuk;
    Texture2D tex;
    Sound ziplamaSesi;
    Sound levelAtlamaSesi;
    bool levelAtlamaCalinmali;
    bool denemeArtmali;
    int aktifTexture;
    
    Texture2D tavuk11;
    Texture2D tavuk12;
    Texture2D tavuk21;
    Texture2D tavuk22;
    Texture2D tavuk31;
    Texture2D tavuk32;
    Texture2D tavuk41;
    Texture2D tavuk42;
    Texture2D tavuk51;
    Texture2D tavuk52;
    Texture2D tavuk61;
    Texture2D tavuk62;

} anaChar;

typedef struct 
{
    Rectangle toprakYapi;
    Rectangle cimYapi;
    Color toprakYapiRengi;
    Color cimYapiRengi;
    Texture2D toprakYapiTex;
    Texture2D cimYapiTex;
} altPlatform;

typedef struct 
{
    Vector2 merkez;
    Texture2D tex;
    bool aktiflik;
    float yariCap;
    bool yumurtaToplandi;
    float hiz;
    size_t kontrol;

} puan[MAX_YUMURTA_SAYISI];

typedef struct 
{
    Rectangle ustKisim;
    Rectangle altKisim;
    float hiz;
} boruCifti;

// Ön tanım kısmı
#pragma region ON TANIM KISMI
    void arkaPlanCizdirme(altPlatform *zemin, Texture2D gokYuzu);
    void tavukCizdirme(anaChar *anaKarakter);
    void tavukGuncelleme(anaChar *anaKarakter, altPlatform *zemin, boruCifti *hareketliBorular);
    void boruCizdirme(boruCifti *hareketliBorular, Texture2D altBoruTex, Texture2D ustBoruTex);
    void boruGuncelleme(boruCifti *hareketliBorular, size_t *kontrol);
    void carpmaKontrol(anaChar *anaKarakter, boruCifti *hareketliBorular, puan *yumurtalar, size_t *kontrol, size_t *yumurtaKontrol, Texture2D olmeMenusu, int *rekor);
    void yumurtaCizdirme(puan *yumurtalar, anaChar *anaKarakter);
    void yumurtaGuncelleme(puan *yumurtalar, boruCifti *hareketliBorular, size_t *yumurtaKontrol);
    void scoreYazdirma(anaChar *anaKarakter);
    void expBar(Rectangle *bar, anaChar *anaKarakter, float *sayac);
    void skorlariGuncelle(int yeniSkor);
#pragma endregion

int main()
{
    // Tavukla İlgili Tanımlama Kısmı
    int rekor = 0;

    float sayac = 0;
    
    anaChar anaKarakter;
    anaKarakter.denemeArtmali = false;
    anaKarakter.levelAtlamaCalinmali = false;
    
    anaKarakter = (anaChar){
        .tavuk = (Rectangle){
            .x = TAVUK_SPAWN_X,
            .y = TAVUK_BASLATMA_Y,
            .width = TAVUK_GENISLIK,
            .height = TAVUK_YUKSEKLIK
        },
        .duseyHiz = 0,
        .kontrol = 1,
        .skor = 0,
        .deneme = 0,
        .aktifTexture = 0
    };
    
    // Zeminle İlgili Tanımlama Kısmı
    altPlatform zemin = (altPlatform){
        .cimYapiRengi = GREEN,
        .cimYapi.x = CIM_X, .cimYapi.y = CIM_Y,
        .cimYapi.width = CIM_GENISLIK, .cimYapi.height = CIM_YUKSEKLIK,
        
        .toprakYapiRengi = DARKBROWN,    
        .toprakYapi.x = 0, .toprakYapi.y = TOPRAK_Y,
        .toprakYapi.width = TOPRAK_GENISLIK, .toprakYapi.height = TOPRAK_YUKSEKLIK     
    };

    // Borularla İlgili Tanımlama Kısmı
    boruCifti hareketliBorular[MAX_BORU_SAYISI];
    size_t kontrol = 1;
    for (int i = 0; i<MAX_BORU_SAYISI; i++){
        hareketliBorular[i].hiz = YATAY_BORU_HIZI;
        hareketliBorular[i].altKisim.x = PENCERE_GENISLIK;
        hareketliBorular[i].ustKisim.x = PENCERE_GENISLIK;
        hareketliBorular[i].altKisim.width = BORU_GENISLIGI;
        hareketliBorular[i].ustKisim.width = BORU_GENISLIGI;
    }

    // Yumurtayla İlgili Tanımlama Kısmı
    size_t yumurtaKontrol = 1;
    puan yumurtalar[MAX_YUMURTA_SAYISI];

    for (size_t i = 0; i<MAX_BORU_SAYISI; i++){
        yumurtalar[i]->yariCap = YUMURTA_YARI_CAP;
        yumurtalar[i]->aktiflik = true;
        yumurtalar[i]->hiz = YATAY_BORU_HIZI;
    }
    yumurtalar[0]->kontrol = 1;

    // exp bar tanımlama kısmı
    Rectangle bar = (Rectangle){
        .x = PENCERE_GENISLIK/16,
        .y = 22 * PENCERE_YUKSEKLIK / 24,
        .width = 1, 
        .height = PENCERE_YUKSEKLIK / 24
    };


    

    InitWindow(PENCERE_GENISLIK, PENCERE_YUKSEKLIK, "Egglets");

    anaKarakter.tavuk11 = (Texture2D)LoadTexture("textures\\tavuk_1_1.png");
    anaKarakter.tavuk12 = (Texture2D)LoadTexture("textures\\tavuk_1_2.png");
    anaKarakter.tavuk21 = (Texture2D)LoadTexture("textures\\tavuk_2_1.png");
    anaKarakter.tavuk22 = (Texture2D)LoadTexture("textures\\tavuk_2_2.png");
    anaKarakter.tavuk31 = (Texture2D)LoadTexture("textures\\tavuk_3_1.png");
    anaKarakter.tavuk32 = (Texture2D)LoadTexture("textures\\tavuk_3_2.png");
    anaKarakter.tavuk41 = (Texture2D)LoadTexture("textures\\tavuk_4_1.png");
    anaKarakter.tavuk42 = (Texture2D)LoadTexture("textures\\tavuk_4_2.png");
    anaKarakter.tavuk51 = (Texture2D)LoadTexture("textures\\tavuk_5_1.png");
    anaKarakter.tavuk52 = (Texture2D)LoadTexture("textures\\tavuk_5_2.png");
    anaKarakter.tavuk61 = (Texture2D)LoadTexture("textures\\tavuk_6_1.png");
    anaKarakter.tavuk62 = (Texture2D)LoadTexture("textures\\tavuk_6_2.png");
    Texture2D altBoruTex = LoadTexture("textures\\agac_boru_alt.png");
    Texture2D ustBoruTex = LoadTexture("textures\\agac_boru_ust.png");
    Texture2D gokYuzu = LoadTexture("textures\\gokyuzu.png");
    Texture2D olmeMenusu = LoadTexture("textures\\olme_menusu.png");
    zemin.toprakYapiTex = LoadTexture("textures\\toprak.png");
    zemin.cimYapiTex = LoadTexture("textures\\cim.png");
    for (size_t i = 0; i<MAX_BORU_SAYISI; i++){
        yumurtalar[i]->tex = LoadTexture("textures\\yumurta.png");
    }

    InitAudioDevice();
    SetTargetFPS(60);

    anaKarakter.ziplamaSesi = LoadSound("sounds\\ziplama_sesi.wav");
    SetSoundVolume(anaKarakter.ziplamaSesi, 0.2f);
    anaKarakter.levelAtlamaSesi = LoadSound("sounds\\level_atlama_sesi.wav");
    SetSoundVolume(anaKarakter.levelAtlamaSesi, 0.4f);

    // ana oyun döngüsü
    while (!WindowShouldClose())
    {   
        BeginDrawing();
        
        if (IsKeyPressed(KEY_F11)){
            ToggleBorderlessWindowed();
        }

        arkaPlanCizdirme(&zemin, gokYuzu);
        
        boruCizdirme(hareketliBorular, altBoruTex, ustBoruTex);
        boruGuncelleme(hareketliBorular, &kontrol);
        
        tavukCizdirme(&anaKarakter);
        tavukGuncelleme(&anaKarakter, &zemin, hareketliBorular);

        yumurtaCizdirme(yumurtalar, &anaKarakter);
        yumurtaGuncelleme(yumurtalar, hareketliBorular, &yumurtaKontrol);

        carpmaKontrol(&anaKarakter, hareketliBorular, yumurtalar, &kontrol, &yumurtaKontrol, olmeMenusu, &rekor);
        
        expBar(&bar, &anaKarakter, &sayac);

        scoreYazdirma(&anaKarakter);

        EndDrawing();
    }

    UnloadSound(anaKarakter.ziplamaSesi);
    UnloadSound(anaKarakter.levelAtlamaSesi);

    CloseAudioDevice();
    CloseWindow();
    return 0;
}

void arkaPlanCizdirme(altPlatform *zemin, Texture2D gokYuzu){
    ClearBackground(RAYWHITE);
    DrawTexture(gokYuzu, 0, 0, RAYWHITE);
    
    DrawTexture(zemin->toprakYapiTex, zemin->toprakYapi.x, zemin->toprakYapi.y, RAYWHITE);
    
    DrawTexture(zemin->cimYapiTex, zemin->cimYapi.x, zemin->cimYapi.y, RAYWHITE);
}

void tavukGuncelleme(anaChar *anaKarakter, altPlatform *zemin, boruCifti *hareketliBorular){
    
    float dt = GetFrameTime(); 
    if (!CheckCollisionRecs(anaKarakter->tavuk, zemin->cimYapi)){ 
        anaKarakter->duseyHiz -= YERCEKIMI * dt;
        if(anaKarakter->kontrol){
            anaKarakter->tavuk.y -= anaKarakter->duseyHiz * dt;
        }
                          
        if (IsKeyPressed(KEY_SPACE) || IsKeyPressed(KEY_UP)){
            anaKarakter->duseyHiz = 300.0f;
            PlaySound(anaKarakter->ziplamaSesi);
        }
        if (anaKarakter->tavuk.y + anaKarakter->tavuk.height > zemin->cimYapi.y){
            anaKarakter->tavuk.y = zemin->cimYapi.y - anaKarakter->tavuk.height; 
        }
    } 
    else{
        if (IsKeyPressed(KEY_SPACE)){
            anaKarakter->duseyHiz = 300.0f;
            anaKarakter->tavuk.y -= anaKarakter->duseyHiz * dt;
        }
    }

}

void tavukCizdirme(anaChar *anaKarakter){
    DrawTexture(anaKarakter->tex, anaKarakter->tavuk.x, anaKarakter->tavuk.y, RAYWHITE);
}

void boruGuncelleme(boruCifti *hareketliBorular, size_t *kontrol){ 

    if (*kontrol){
        for (size_t i = 0; i<MAX_BORU_SAYISI; i++){

            int rastgeleYukseklik = GetRandomValue(TAVUK_YUKSEKLIK, PENCERE_YUKSEKLIK - TOPRAK_YUKSEKLIK - 4 * TAVUK_YUKSEKLIK);
 
            hareketliBorular[i].ustKisim.x = PENCERE_GENISLIK + i * (3 * PENCERE_GENISLIK / 8);
            hareketliBorular[i].ustKisim.y = 0;
            hareketliBorular[i].ustKisim.width = BORU_GENISLIGI;
            hareketliBorular[i].ustKisim.height = rastgeleYukseklik;

            hareketliBorular[i].altKisim.x = hareketliBorular[i].ustKisim.x;
            hareketliBorular[i].altKisim.y = rastgeleYukseklik + 3 * TAVUK_YUKSEKLIK;
            hareketliBorular[i].altKisim.width = BORU_GENISLIGI;

            float zeminBaslangicY = (5 * PENCERE_YUKSEKLIK / 6.0f);
            hareketliBorular[i].altKisim.height = zeminBaslangicY - hareketliBorular[i].altKisim.y;
            
        }
        
        *kontrol = 0;
    }

    if (hareketliBorular[0].altKisim.x <= -hareketliBorular[0].altKisim.width){
        
        for (size_t i = 0; i < MAX_BORU_SAYISI - 1; i++) {
            hareketliBorular[i] = hareketliBorular[i + 1];
        }

        int sonIndex = MAX_BORU_SAYISI - 1;
        int rastgeleYukseklik = GetRandomValue(TAVUK_YUKSEKLIK, PENCERE_YUKSEKLIK - TOPRAK_YUKSEKLIK - 4 * TAVUK_YUKSEKLIK);

        hareketliBorular[sonIndex].ustKisim.x = hareketliBorular[sonIndex - 1].ustKisim.x + (3 * PENCERE_GENISLIK / 8);
        hareketliBorular[sonIndex].ustKisim.y = 0;
        hareketliBorular[sonIndex].ustKisim.width = BORU_GENISLIGI;
        hareketliBorular[sonIndex].ustKisim.height = rastgeleYukseklik;

        hareketliBorular[sonIndex].altKisim.x = hareketliBorular[sonIndex].ustKisim.x;
        

        hareketliBorular[sonIndex].altKisim.y = rastgeleYukseklik + (3 * TAVUK_YUKSEKLIK);
        
        hareketliBorular[sonIndex].altKisim.width = BORU_GENISLIGI;

        float zeminBaslangicY = (5 * PENCERE_YUKSEKLIK / 6.0f);
        hareketliBorular[sonIndex].altKisim.height = zeminBaslangicY - hareketliBorular[sonIndex].altKisim.y;
        
    }

    for (size_t i = 0; i < MAX_BORU_SAYISI; i++){
        hareketliBorular[i].altKisim.x -= hareketliBorular[i].hiz;
        hareketliBorular[i].ustKisim.x -= hareketliBorular[i].hiz;
    }
    
}

void boruCizdirme(boruCifti *hareketliBorular, Texture2D altBoruTex, Texture2D ustBoruTex){

    for (size_t i = 0; i<MAX_BORU_SAYISI; i++){
        
        DrawTexturePro
        (
        altBoruTex,
        (Rectangle){0, 0, altBoruTex.width, hareketliBorular[i].altKisim.height},
        hareketliBorular[i].altKisim,
        (Vector2){0, 0},
        0,
        RAYWHITE
        );
 
        DrawTexturePro
        (
        ustBoruTex,
        (Rectangle){0, ustBoruTex.height-hareketliBorular[i].ustKisim.height, ustBoruTex.width, hareketliBorular[i].ustKisim.height},
        hareketliBorular[i].ustKisim,
        (Vector2){0, 0},
        0,
        RAYWHITE
        );
    }

    
}

void carpmaKontrol(anaChar *anaKarakter, boruCifti *hareketliBorular, puan *yumurtalar, size_t *kontrol, size_t *yumurtaKontrol, Texture2D olmeMenusu, int *rekor){
    
    for (size_t i = 0; i<MAX_BORU_SAYISI; i++){
        
        // tavuk borulardan birine çarparsa
        if (CheckCollisionRecs(anaKarakter->tavuk, hareketliBorular[i].altKisim)
        || CheckCollisionRecs(anaKarakter->tavuk, hareketliBorular[i].ustKisim)
        || anaKarakter->tavuk.y <= 0)
        {
            anaKarakter->kontrol = 0;
  
            // Attempts kısmı
            if (!anaKarakter->denemeArtmali){    
                anaKarakter->deneme += 1;
                anaKarakter->denemeArtmali = true;

                skorlariGuncelle(anaKarakter->skor);
            }

            // Hareketi durdur
            for (size_t i = 0; i<MAX_BORU_SAYISI; i++){
                hareketliBorular[i].hiz = 0;
                yumurtalar[i]->hiz = 0;
            }

            /*------------------------ÖLME MENÜSÜ----------------------------*/

            DrawTexture(olmeMenusu, PENCERE_GENISLIK/8, PENCERE_YUKSEKLIK/8, RAYWHITE);
            // Menüde score yazdırma
            DrawTextPro(
                LoadFont("fonts\\PressStart2P-Regular.ttf"),
                TextFormat("%d", anaKarakter->skor),
                (Vector2){505, 164},
                (Vector2){0, 0},
                0.0f,
                29.0f,
                1.0f,
                RAYWHITE
            ); 

            // Menüde attempts yazdırma
            DrawTextPro(
                LoadFont("fonts\\PressStart2P-Regular.ttf"),
                TextFormat("%d", anaKarakter->deneme),
                (Vector2){562, 278},
                (Vector2){0, 0},
                0.0f,
                29.0f,
                1.0f,
                RAYWHITE
            );

            // Menüde Highscore yazdırma
            FILE *rekorAlma = fopen("playerDatas\\rekorlar.txt", "r"); 
            if (rekorAlma != NULL){
                fscanf(rekorAlma, "%d", rekor);
            }
            fclose(rekorAlma);

            DrawTextPro(
                LoadFont("fonts\\PressStart2P-Regular.ttf"),
                TextFormat("%d", *rekor),
                (Vector2){583, 220},
                (Vector2){0, 0},
                0.0f,
                29.0f,
                1.0f,
                RAYWHITE
            );  
        }

        // Restart attırma kısmı
        if (hareketliBorular[i].hiz == 0 && IsKeyPressed(KEY_R)){
            *kontrol = 1;
            *yumurtaKontrol = 1;
            anaKarakter->denemeArtmali = false;
            anaKarakter->skor = 0;
            anaKarakter->kontrol = 1;
            anaKarakter->tavuk.y = TAVUK_BASLATMA_Y;
            hareketliBorular[i].hiz = YATAY_BORU_HIZI;
            yumurtalar[i]->hiz = YATAY_BORU_HIZI; 
        }

    }
    
}

void yumurtaCizdirme(puan *yumurtalar, anaChar *anaKarakter){
    
    for (size_t i = 0; i<MAX_BORU_SAYISI; i++){

        if (!yumurtalar[i]->yumurtaToplandi 
            && CheckCollisionCircleRec(yumurtalar[i]->merkez, 7 * yumurtalar[i]->yariCap / 10, anaKarakter->tavuk)
            && yumurtalar[i]->aktiflik) 
        {
            yumurtalar[i]->yumurtaToplandi = true;
            yumurtalar[i]->aktiflik = false;
            anaKarakter->skor += 1;
        }

        if (yumurtalar[i]->aktiflik){;
            DrawTexture(yumurtalar[i]->tex,
                        yumurtalar[i]->merkez.x - yumurtalar[i]->yariCap,
                        yumurtalar[i]->merkez.y - yumurtalar[i]->yariCap,
                        RAYWHITE);
        }
    
    }  
}

void yumurtaGuncelleme(puan *yumurtalar, boruCifti *hareketliBorular, size_t *yumurtaKontrol){

    if (*yumurtaKontrol){
        for (size_t i = 0; i<MAX_BORU_SAYISI; i++){
            yumurtalar[i]->merkez.x = hareketliBorular[i].altKisim.x + 8 * BORU_GENISLIGI / 14;
            yumurtalar[i]->merkez.y = hareketliBorular[i].altKisim.y - 3 * TAVUK_YUKSEKLIK / 2;
            yumurtalar[i]->aktiflik = true;
            yumurtalar[i]->yumurtaToplandi = false;
        }
        *yumurtaKontrol = 0;
    }


    

    if (yumurtalar[0]->merkez.x <= -(yumurtalar[0]->yariCap + BORU_GENISLIGI/2)){
        size_t sonIndex = MAX_BORU_SAYISI-1;

        for (int j = 0; j<sonIndex; j++){
            
            yumurtalar[j]->merkez.x = yumurtalar[j+1]->merkez.x;
            yumurtalar[j]->merkez.y = yumurtalar[j+1]->merkez.y;
            yumurtalar[j]->aktiflik = yumurtalar[j+1]->aktiflik;
            yumurtalar[j]->yumurtaToplandi = yumurtalar[j+1]->yumurtaToplandi;
            
        }
        
        yumurtalar[sonIndex]->merkez.x = hareketliBorular[sonIndex].altKisim.x + 8 * BORU_GENISLIGI / 14;
        yumurtalar[sonIndex]->merkez.y = hareketliBorular[sonIndex].altKisim.y - 3 * TAVUK_YUKSEKLIK / 2;
        yumurtalar[sonIndex]->aktiflik = true;
        yumurtalar[sonIndex]->yumurtaToplandi = false;
    }

    for (size_t i = 0; i<MAX_BORU_SAYISI; i++){
        yumurtalar[i]->merkez.x -= yumurtalar[i]->hiz;
    }
}

void scoreYazdirma(anaChar *anaKarakter){
    DrawText(TextFormat("SCORE : %d", anaKarakter->skor), 4 * PENCERE_GENISLIK / 16, 22 * PENCERE_YUKSEKLIK / 24, 18, WHITE);
}

void expBar(Rectangle *bar, anaChar *anaKarakter, float *sayac){

    Color barRengi;
    float dt = GetFrameTime();
    // level 1 BRONZE
    if (anaKarakter->skor >= 0 && anaKarakter->skor < 20){
        barRengi = BROWN;    

        *sayac += dt;
        
        if (*sayac >= 0.15f){
            anaKarakter->aktifTexture = !anaKarakter->aktifTexture;
            *sayac = 0.0f;
        }

        if (anaKarakter->aktifTexture) anaKarakter->tex = anaKarakter->tavuk12;
        else anaKarakter->tex = anaKarakter->tavuk11;
        
        bar->width = (anaKarakter->skor % 20) * 5;
        DrawRectangle(bar->x - 1, bar->y - 1, PENCERE_GENISLIK/8, bar->height + 2, BLACK);
        DrawRectangleRec(*bar, barRengi);
    }

    // level 2 IRON
    else if (anaKarakter->skor >= 20 && anaKarakter->skor < 40){
        barRengi = WHITE;
        
        *sayac += dt;
        
        if (*sayac >= 0.15f){
            anaKarakter->aktifTexture = !anaKarakter->aktifTexture;
            *sayac = 0.0f;
        }

        if (anaKarakter->aktifTexture) anaKarakter->tex = anaKarakter->tavuk22;
        else anaKarakter->tex = anaKarakter->tavuk21;

        bar->width = (anaKarakter->skor % 20) * 5;
        DrawRectangle(bar->x - 1, bar->y - 1, PENCERE_GENISLIK/8, bar->height + 2, BLACK);
        DrawRectangleRec(*bar, barRengi);
    } 

    // level 3 REDSTONE
    else if (anaKarakter->skor >= 40 && anaKarakter->skor < 60){
        barRengi = RED;
        
        *sayac += dt;
        
        if (*sayac >= 0.15f){
            anaKarakter->aktifTexture = !anaKarakter->aktifTexture;
            *sayac = 0.0f;
        }

        if (anaKarakter->aktifTexture) anaKarakter->tex = anaKarakter->tavuk32;
        else anaKarakter->tex = anaKarakter->tavuk31;

        bar->width = (anaKarakter->skor % 20) * 5;
        DrawRectangle(bar->x - 1, bar->y - 1, PENCERE_GENISLIK/8, bar->height + 2, BLACK);
        DrawRectangleRec(*bar, barRengi);
    }

    // level 4 GOLDEN
    else if (anaKarakter->skor >= 60 && anaKarakter->skor < 80){
        barRengi = GOLD;
        
        *sayac += dt;
        
        if (*sayac >= 0.15f){
            anaKarakter->aktifTexture = !anaKarakter->aktifTexture;
            *sayac = 0.0f;
        }

        if (anaKarakter->aktifTexture) anaKarakter->tex = anaKarakter->tavuk42;
        else anaKarakter->tex = anaKarakter->tavuk41;

        bar->width = (anaKarakter->skor % 20) * 5;
        DrawRectangle(bar->x - 1, bar->y - 1, PENCERE_GENISLIK/8, bar->height + 2, BLACK);
        DrawRectangleRec(*bar, barRengi);
    }

    // level 5 EMERALD
    else if (anaKarakter->skor >= 80 && anaKarakter->skor < 100){
        barRengi = GREEN;
        
        *sayac += dt;
        
        if (*sayac >= 0.15f){
            anaKarakter->aktifTexture = !anaKarakter->aktifTexture;
            *sayac = 0.0f;
        }

        if (anaKarakter->aktifTexture) anaKarakter->tex = anaKarakter->tavuk52;
        else anaKarakter->tex = anaKarakter->tavuk51;

        bar->width = (anaKarakter->skor % 20) * 5;
        DrawRectangle(bar->x - 1, bar->y - 1, PENCERE_GENISLIK/8, bar->height + 2, BLACK);
        DrawRectangleRec(*bar, barRengi);
    }

    // level 6 DIAMOND
    else if (anaKarakter->skor >= 100){

        barRengi = SKYBLUE;
        
        *sayac += dt;
        
        if (*sayac >= 0.15f){
            anaKarakter->aktifTexture = !anaKarakter->aktifTexture;
            *sayac = 0.0f;
        }

        if (anaKarakter->aktifTexture) anaKarakter->tex = anaKarakter->tavuk62;
        else anaKarakter->tex = anaKarakter->tavuk61;

        bar->width = 100;
        DrawRectangle(bar->x - 1, bar->y - 1, PENCERE_GENISLIK/8, bar->height + 2, BLACK);
        DrawRectangleRec(*bar, barRengi);
        DrawText("LVL MAX", bar->x + 3, bar->y, 20, BLACK);
    }

    /*------------level atlama sesi çaldırma kısmı-------------*/
    if (anaKarakter->skor % 20 == 0 && anaKarakter->skor != 0 && !anaKarakter->levelAtlamaCalinmali){
        PlaySound(anaKarakter->levelAtlamaSesi);
        anaKarakter->levelAtlamaCalinmali = true;
    }
    if (anaKarakter->skor % 20 != 0){
        anaKarakter->levelAtlamaCalinmali = false;
    }
}

void skorlariGuncelle(int yeniSkor) {
    int skorlar[6]; 
    int skorSayisi = 0;

    // Mevcut skorları dosyadan oku
    FILE *dosya = fopen("playerDatas\\rekorlar.txt", "r");
    if (dosya != NULL) {
        while (skorSayisi < 5 && fscanf(dosya, "%d", &skorlar[skorSayisi]) != EOF) {
            skorSayisi++;
        }
        fclose(dosya);
    }

    // Yeni skoru listenin sonuna ekle
    skorlar[skorSayisi] = yeniSkor;
    skorSayisi++;

    // Sıralama
    for (int i = 0; i < skorSayisi - 1; i++) {
        for (int j = 0; j < skorSayisi - i - 1; j++) {
            if (skorlar[j] < skorlar[j + 1]) {
                int temp = skorlar[j];
                skorlar[j] = skorlar[j + 1];
                skorlar[j + 1] = temp;
            }
        }
    }

    // En yüksek 5 taneyi dosyaya geri yaz
    dosya = fopen("playerDatas\\rekorlar.txt", "w");
    if (dosya != NULL) {
        int limit = (skorSayisi < 5) ? skorSayisi : 5;
        for (int i = 0; i < limit; i++) {
            fprintf(dosya, "%d\n", skorlar[i]);
        }
        fclose(dosya);
    }
}