#include <stdio.h>

#define MAX_SUREC 50
#define GANTT_SATIR_LIMITI 6


void veri_oku(int *n, int pid[], int gelis[], int cpu_suresi[], int *quantum) {
    int i;
    printf("Surec sayisini giriniz (1-%d): ", MAX_SUREC);
    scanf("%d", n);

    for (i = 0; i < *n; i++) {
        pid[i] = i + 1;
        printf("P%d icin Gelis Zamani ve CPU Suresi: ", pid[i]);
        scanf("%d %d", &gelis[i], &cpu_suresi[i]);
    }

    printf("Round Robin icin Zaman Dilimi (Quantum) giriniz: ");
    scanf("%d", quantum);
}

void sistemi_sifirla(int n, const int cpu_suresi[], int kalan_sure[], int bitis[], int donus[], int bekleme[], int tamamlandi[]) {
    int i;
    for (i = 0; i < n; i++) {
        kalan_sure[i] = cpu_suresi[i];
        bitis[i] = 0;
        donus[i] = 0;
        bekleme[i] = 0;
        tamamlandi[i] = 0;
    }
}

void gantt_blok_yaz(int pid, int baslangic, int bitis, int reset) {
    static int satir_blok_sayaci = 0;

    if (reset == 1) {
        if (satir_blok_sayaci > 0) {
            printf("\n");
        }
        satir_blok_sayaci = 0;
        return;
    }

    if (pid == -1) {
        printf("[BOS %d-%d] ", baslangic, bitis);
    } else {
        printf("[P%d %d-%d] ", pid, baslangic, bitis);
    }

    satir_blok_sayaci++;
    if (satir_blok_sayaci == GANTT_SATIR_LIMITI) {
        printf("\n");
        satir_blok_sayaci = 0;
    }
}

void ortalamalari_hesapla(int n, const int bekleme[], const int donus[], double *ort_bekleme, double *ort_donus) {
    int i;
    double toplam_bekleme = 0.0;
    double toplam_donus = 0.0;

    for (i = 0; i < n; i++) {
        toplam_bekleme += bekleme[i];
        toplam_donus += donus[i];
    }

    *ort_bekleme = toplam_bekleme / n;
    *ort_donus = toplam_donus / n;
}

void sonuclari_yazdir(int n, const int pid[], const int gelis[], const int cpu_suresi[], const int bitis[], const int donus[], const int bekleme[], int baglam_degisimi, double ort_bekleme, double ort_donus) {
    int i, p_no;

    printf("\nSurec\tGelis\tCPU\tBitis\tDonus\tBekleme\n");
    printf("------------------------------------------------\n");

    for (p_no = 1; p_no <= n; p_no++) {
        for (i = 0; i < n; i++) {
            if (pid[i] == p_no) {
                printf("P%d\t%d\t%d\t%d\t%d\t%d\n",
                       pid[i], gelis[i], cpu_suresi[i], bitis[i], donus[i], bekleme[i]);
                break;
            }
        }
    }

    printf("\nOrtalama Bekleme Suresi : %.2f\n", ort_bekleme);
    printf("Ortalama Donus Suresi   : %.2f\n", ort_donus);
    printf("Baglam Degisimi Sayisi  : %d\n", baglam_degisimi);
}

void calistir_fcfs(int n, const int orijinal_pid[], const int orijinal_gelis[], const int orijinal_cpu[], double *ort_bekleme, double *ort_donus) {
    int pid[MAX_SUREC], gelis[MAX_SUREC], cpu[MAX_SUREC];
    int kalan[MAX_SUREC], bitis[MAX_SUREC], donus[MAX_SUREC], bekleme[MAX_SUREC], tamamlandi[MAX_SUREC];
    int i, j, temp;
    int zaman = 0;
    int baglam_degisimi = 0;
    int son_calisan_pid = -1;

    for (i = 0; i < n; i++) {
        pid[i] = orijinal_pid[i];
        gelis[i] = orijinal_gelis[i];
        cpu[i] = orijinal_cpu[i];
    }
    sistemi_sifirla(n, cpu, kalan, bitis, donus, bekleme, tamamlandi);

    for (i = 0; i < n - 1; i++) {
        for (j = i + 1; j < n; j++) {
            if (gelis[j] < gelis[i] || (gelis[j] == gelis[i] && pid[j] < pid[i])) {
                temp = gelis[i]; gelis[i] = gelis[j]; gelis[j] = temp;
                temp = pid[i];   pid[i] = pid[j];     pid[j] = temp;
                temp = cpu[i];   cpu[i] = cpu[j];     cpu[j] = temp;
            }
        }
    }

    printf("\n==================== FCFS ALGORITMASI ====================\n");
    printf("Gantt Semasi:\n");
    gantt_blok_yaz(0, 0, 0, 1); 

    for (i = 0; i < n; i++) {
        if (zaman < gelis[i]) {
            gantt_blok_yaz(-1, zaman, gelis[i], 0);
            zaman = gelis[i];
        }

        if (son_calisan_pid != -1 && son_calisan_pid != pid[i]) {
            baglam_degisimi++;
        }

        gantt_blok_yaz(pid[i], zaman, zaman + cpu[i], 0);
        zaman += cpu[i];
        son_calisan_pid = pid[i];

        bitis[i] = zaman;
        donus[i] = bitis[i] - gelis[i];
        bekleme[i] = donus[i] - cpu[i];
    }
    gantt_blok_yaz(0, 0, 0, 1); 

    ortalamalari_hesapla(n, bekleme, donus, ort_bekleme, ort_donus);
    sonuclari_yazdir(n, pid, gelis, cpu, bitis, donus, bekleme, baglam_degisimi, *ort_bekleme, *ort_donus);
}

void calistir_sjf(int n, const int pid[], const int gelis[], const int cpu[], double *ort_bekleme, double *ort_donus) {
    int kalan[MAX_SUREC], bitis[MAX_SUREC], donus[MAX_SUREC], bekleme[MAX_SUREC], tamamlandi[MAX_SUREC];
    int i, tamamlanan_sayisi = 0;
    int zaman = 0;
    int baglam_degisimi = 0;
    int son_calisan_pid = -1;

    sistemi_sifirla(n, cpu, kalan, bitis, donus, bekleme, tamamlandi);

    printf("\n==================== SJF ALGORITMASI =====================\n");
    printf("Gantt Semasi:\n");
    gantt_blok_yaz(0, 0, 0, 1);

    while (tamamlanan_sayisi < n) {
        int secilen = -1;

        for (i = 0; i < n; i++) {
            if (tamamlandi[i] == 0 && gelis[i] <= zaman) {
                if (secilen == -1) {
                    secilen = i;
                } else {
                    if (cpu[i] < cpu[secilen] ||
                       (cpu[i] == cpu[secilen] && gelis[i] < gelis[secilen]) ||
                       (cpu[i] == cpu[secilen] && gelis[i] == gelis[secilen] && pid[i] < pid[secilen])) {
                        secilen = i;
                    }
                }
            }
        }

        if (secilen == -1) {
            int en_erken_gelis = -1;
            for (i = 0; i < n; i++) {
                if (tamamlandi[i] == 0) {
                    if (en_erken_gelis == -1 || gelis[i] < en_erken_gelis) {
                        en_erken_gelis = gelis[i];
                    }
                }
            }
            gantt_blok_yaz(-1, zaman, en_erken_gelis, 0);
            zaman = en_erken_gelis;
            continue;
        }

        if (son_calisan_pid != -1 && son_calisan_pid != pid[secilen]) {
            baglam_degisimi++;
        }

        gantt_blok_yaz(pid[secilen], zaman, zaman + cpu[secilen], 0);
        zaman += cpu[secilen];
        son_calisan_pid = pid[secilen];

        bitis[secilen] = zaman;
        donus[secilen] = bitis[secilen] - gelis[secilen];
        bekleme[secilen] = donus[secilen] - cpu[secilen];
        tamamlandi[secilen] = 1;
        tamamlanan_sayisi++;
    }
    gantt_blok_yaz(0, 0, 0, 1);

    ortalamalari_hesapla(n, bekleme, donus, ort_bekleme, ort_donus);
    sonuclari_yazdir(n, pid, gelis, cpu, bitis, donus, bekleme, baglam_degisimi, *ort_bekleme, *ort_donus);
}

void calistir_rr(int n, const int pid[], const int gelis[], const int cpu[], int quantum, double *ort_bekleme, double *ort_donus) {
    int kalan[MAX_SUREC], bitis[MAX_SUREC], donus[MAX_SUREC], bekleme[MAX_SUREC], tamamlandi[MAX_SUREC];
    int i, tamamlanan_sayisi = 0;
    int zaman = 0;
    int baglam_degisimi = 0;
    int son_calisan_pid = -1;

    sistemi_sifirla(n, cpu, kalan, bitis, donus, bekleme, tamamlandi);

    printf("\n================= ROUND ROBIN ALGORITMASI ================\n");
    printf("Gantt Semasi:\n");
    gantt_blok_yaz(0, 0, 0, 1);

    while (tamamlanan_sayisi < n) {
        int turda_calisan_oldu = 0;

        for (i = 0; i < n; i++) {
            if (tamamlandi[i] == 0 && gelis[i] <= zaman) {
                int calisma_suresi = (kalan[i] < quantum) ? kalan[i] : quantum;

                if (son_calisan_pid != -1 && son_calisan_pid != pid[i]) {
                    baglam_degisimi++;
                }

                gantt_blok_yaz(pid[i], zaman, zaman + calisma_suresi, 0);
                zaman += calisma_suresi;
                kalan[i] -= calisma_suresi;
                son_calisan_pid = pid[i];
                turda_calisan_oldu = 1;

                if (kalan[i] == 0) {
                    tamamlandi[i] = 1;
                    tamamlanan_sayisi++;
                    bitis[i] = zaman;
                    donus[i] = bitis[i] - gelis[i];
                    bekleme[i] = donus[i] - cpu[i];
                }
            }
        }

        if (turda_calisan_oldu == 0 && tamamlanan_sayisi < n) {
            int en_erken_gelis = -1;
            for (i = 0; i < n; i++) {
                if (tamamlandi[i] == 0) {
                    if (en_erken_gelis == -1 || gelis[i] < en_erken_gelis) {
                        en_erken_gelis = gelis[i];
                    }
                }
            }
            gantt_blok_yaz(-1, zaman, en_erken_gelis, 0);
            zaman = en_erken_gelis;
        }
    }
    gantt_blok_yaz(0, 0, 0, 1);

    ortalamalari_hesapla(n, bekleme, donus, ort_bekleme, ort_donus);
    sonuclari_yazdir(n, pid, gelis, cpu, bitis, donus, bekleme, baglam_degisimi, *ort_bekleme, *ort_donus);
}

void algoritmalari_karsilastir(double fcfs_bek, double sjf_bek, double rr_bek) {
    printf("\n==================== KARSILASTIRMA =======================\n");
    printf("FCFS Ortalama Bekleme        : %.2f\n", fcfs_bek);
    printf("SJF Ortalama Bekleme         : %.2f\n", sjf_bek);
    printf("Round Robin Ortalama Bekleme : %.2f\n", rr_bek);
    printf("----------------------------------------------------------\n");

    if (fcfs_bek <= sjf_bek && fcfs_bek <= rr_bek) {
        printf("En dusuk ortalama bekleme suresine sahip algoritma: FCFS (%.2f)\n", fcfs_bek);
    } else if (sjf_bek <= fcfs_bek && sjf_bek <= rr_bek) {
        printf("En dusuk ortalama bekleme suresine sahip algoritma: SJF (%.2f)\n", sjf_bek);
    } else {
        printf("En dusuk ortalama bekleme suresine sahip algoritma: Round Robin (%.2f)\n", rr_bek);
    }
}

int main(void) {
    int n, quantum;
    int pid[MAX_SUREC], gelis[MAX_SUREC], cpu_suresi[MAX_SUREC];
    double fcfs_ort_bek, fcfs_ort_don;
    double sjf_ort_bek, sjf_ort_don;
    double rr_ort_bek, rr_ort_don;

    veri_oku(&n, pid, gelis, cpu_suresi, &quantum);

    calistir_fcfs(n, pid, gelis, cpu_suresi, &fcfs_ort_bek, &fcfs_ort_don);
    calistir_sjf(n, pid, gelis, cpu_suresi, &sjf_ort_bek, &sjf_ort_don);
    calistir_rr(n, pid, gelis, cpu_suresi, quantum, &rr_ort_bek, &rr_ort_don);

    algoritmalari_karsilastir(fcfs_ort_bek, sjf_ort_bek, rr_ort_bek);

    return 0;
}
