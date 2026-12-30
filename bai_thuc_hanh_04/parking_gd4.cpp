#include <algorithm>
#include <climits>
#include <iomanip>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
using namespace std;

// ===================== LOP CO SO TRUU TUONG =====================
class phuong_tien {
protected:
    int ma_xe;
    int gio_vao;          // 0-23
    int tg_do;    // 1-23

    // Quy tac gio cao diem / thap diem dung chung cho moi loai xe
    double tinh_phi_theo_don_gia(double don_gia) const {
        bool cao_diem = (gio_vao >= 6 && gio_vao <= 9) ||
                    (gio_vao >= 15 && gio_vao <= 18);
        double he_so_dau = cao_diem ? 1.30 : 0.95;
        return don_gia * (min(tg_do, 2) * he_so_dau +
                       max(tg_do - 2, 0) * 0.90);
    }

    // Phan thong tin chung, lop con goi roi in them thuoc tinh rieng
    void hien_thi_chung() const {
        cout << "  ID: " << ma_xe << " | " << lay_loai_xe()
             << " | " << gio_vao << "h | " << tg_do << "h"
             << " | Phi: $" << fixed << setprecision(2) << tinh_phi();
    }

public:
    phuong_tien(int ma, int gio, int tg)
        : ma_xe(ma), gio_vao(gio), tg_do(tg) {}
    virtual ~phuong_tien() {}

    int lay_ma_xe() const { return ma_xe; }
    int lay_gio_vao() const { return gio_vao; }
    int lay_tg_do() const { return tg_do; }
    void dat_ma_xe(int ma) { ma_xe = ma; }
    void dat_gio_vao(int gio) { gio_vao = gio; }
    void dat_tg_do(int tg) { tg_do = tg; }

    virtual double tinh_phi() const = 0;
    virtual void hien_thi() const = 0;
    virtual string lay_loai_xe() const = 0;
    // Sao chep da hinh: can cho sao chep sau cua bai_xe
    virtual phuong_tien* nhan_ban() const = 0;
};

// ===================== CAC LOP CON =====================
class o_to final : public phuong_tien {
private:
    int so_cho;
public:
    o_to(int ma, int gio, int tg, int cho)
        : phuong_tien(ma, gio, tg), so_cho(cho) {}
    double tinh_phi() const override { return tinh_phi_theo_don_gia(6.0); }
    void hien_thi() const override {
        hien_thi_chung();
        cout << " | So cho: " << so_cho << "\n";
    }
    string lay_loai_xe() const override { return "Car"; }
    phuong_tien* nhan_ban() const override { return new o_to(*this); }
};

class xe_may final : public phuong_tien {
private:
    int phan_khoi;     // cc
public:
    xe_may(int ma, int gio, int tg, int dung_tich)
        : phuong_tien(ma, gio, tg), phan_khoi(dung_tich) {}
    double tinh_phi() const override { return tinh_phi_theo_don_gia(4.0); }
    void hien_thi() const override {
        hien_thi_chung();
        cout << " | Phan khoi: " << phan_khoi << "cc\n";
    }
    string lay_loai_xe() const override { return "Motorcycle"; }
    phuong_tien* nhan_ban() const override { return new xe_may(*this); }
};

class xe_dap final : public phuong_tien {
private:
    bool la_xe_dien;
public:
    xe_dap(int ma, int gio, int tg, bool xe_dien)
        : phuong_tien(ma, gio, tg), la_xe_dien(xe_dien) {}
    double tinh_phi() const override { return tinh_phi_theo_don_gia(2.0); }
    void hien_thi() const override {
        hien_thi_chung();
        cout << " | " << (la_xe_dien ? "Xe dap dien" : "Xe dap thuong") << "\n";
    }
    string lay_loai_xe() const override { return "Bicycle"; }
    phuong_tien* nhan_ban() const override { return new xe_dap(*this); }
};

// Thong ke phi theo ten loai xe
struct thong_ke_phi {
    int dem;
    double tong;
    thong_ke_phi() : dem(0), tong(0) {}
};

// ===================== BAI DO XE =====================
class bai_xe {
private:
    int ma_bai;
    char kich_thuoc;
    int suc_chua;
    int so_xe;
    phuong_tien** ds_xe;

    void giai_phong();
    void hoan_doi(bai_xe& khac);
    int tim_xe(int ma) const;

public:
    bai_xe(int ma, char kt);
    ~bai_xe();
    bai_xe(const bai_xe& khac);
    bai_xe& operator=(const bai_xe& khac);

    void doi_suc_chua(int suc_chua_moi);
    bool them_xe(phuong_tien* xe);    // bai nhan quyen so huu con tro xe
    bool lay_xe_ra(int ma);

    int lay_ma_bai() const { return ma_bai; }
    int lay_suc_chua() const { return suc_chua; }
    bool chua(int ma) const { return tim_xe(ma) != -1; }

    void hien_thi_bai() const;
    int hien_thi_theo_loai(const string& loai) const;
    void gom_phi(map<string, thong_ke_phi>& bang_phi) const;
};

bai_xe::bai_xe(int ma, char kt)
    : ma_bai(ma), kich_thuoc(kt),
      suc_chua(kt == 'S' ? 1 : kt == 'M' ? 2 : 3),
      so_xe(0), ds_xe(nullptr) {
    ds_xe = new phuong_tien*[suc_chua]();
}

void bai_xe::giai_phong() {
    for (int i = 0; i < so_xe; i++)
        delete ds_xe[i];             // goi ham huy ao
    delete[] ds_xe;
    ds_xe = nullptr;
    so_xe = 0;
    suc_chua = 0;
}

bai_xe::~bai_xe() { giai_phong(); }

bai_xe::bai_xe(const bai_xe& khac)
    : ma_bai(khac.ma_bai), kich_thuoc(khac.kich_thuoc), suc_chua(khac.suc_chua),
      so_xe(0), ds_xe(nullptr) {
    ds_xe = new phuong_tien*[suc_chua]();
    try {
        for (; so_xe < khac.so_xe; so_xe++)
            ds_xe[so_xe] = khac.ds_xe[so_xe]->nhan_ban();
    } catch (...) {
        giai_phong();
        throw;
    }
}

void bai_xe::hoan_doi(bai_xe& khac) {
    swap(ma_bai, khac.ma_bai);
    swap(kich_thuoc, khac.kich_thuoc);
    swap(suc_chua, khac.suc_chua);
    swap(so_xe, khac.so_xe);
    swap(ds_xe, khac.ds_xe);
}

bai_xe& bai_xe::operator=(const bai_xe& khac) {
    if (this != &khac) {
        bai_xe ban_sao(khac);
        hoan_doi(ban_sao);
    }
    return *this;
}

int bai_xe::tim_xe(int ma) const {
    for (int i = 0; i < so_xe; i++)
        if (ds_xe[i]->lay_ma_xe() == ma) return i;
    return -1;
}

void bai_xe::doi_suc_chua(int suc_chua_moi) {
    if (suc_chua_moi <= 0 || suc_chua_moi < so_xe) return;
    phuong_tien** moi = new phuong_tien*[suc_chua_moi]();
    copy(ds_xe, ds_xe + so_xe, moi);   // chi chep con tro
    delete[] ds_xe;                                        // khong delete tung xe
    ds_xe = moi;
    suc_chua = suc_chua_moi;
}

bool bai_xe::them_xe(phuong_tien* xe) {
    if (xe == nullptr) return false;
    if (chua(xe->lay_ma_xe())) {
        delete xe;                       // tu choi thi huy de khong ro ri
        return false;
    }
    if (so_xe == suc_chua) {
        try {
            doi_suc_chua(suc_chua * 2);
        } catch (...) {
            delete xe;
            throw;
        }
    }
    ds_xe[so_xe++] = xe;
    return true;
}

bool bai_xe::lay_xe_ra(int ma) {
    int vt = tim_xe(ma);
    if (vt == -1) return false;
    delete ds_xe[vt];
    for (int i = vt; i < so_xe - 1; i++)
        ds_xe[i] = ds_xe[i + 1];
    ds_xe[--so_xe] = nullptr;
    return true;
}

void bai_xe::hien_thi_bai() const {
    cout << "Bai " << ma_bai << " [" << kich_thuoc << "] "
         << so_xe << "/" << suc_chua << " xe\n";
    for (int i = 0; i < so_xe; i++)
        ds_xe[i]->hien_thi();
}

int bai_xe::hien_thi_theo_loai(const string& loai) const {
    int dem = 0;
    for (int i = 0; i < so_xe; i++) {
        if (ds_xe[i]->lay_loai_xe() != loai) continue;
        if (dem == 0) cout << "Bai " << ma_bai << ":\n";
        ds_xe[i]->hien_thi();
        dem++;
    }
    return dem;
}

void bai_xe::gom_phi(map<string, thong_ke_phi>& bang_phi) const {
    for (int i = 0; i < so_xe; i++) {
        thong_ke_phi& s = bang_phi[ds_xe[i]->lay_loai_xe()];
        s.dem++;
        s.tong += ds_xe[i]->tinh_phi();
    }
}

// ===================== NHAP LIEU =====================
struct het_du_lieu {};

string nhap_chuoi(const string& loi_nhac) {
    string dong;
    cout << loi_nhac;
    if (!getline(cin, dong)) throw het_du_lieu();
    istringstream in(dong);
    string tu, du;
    in >> tu;
    if (in >> du) tu.clear();      // nhap thua tu -> khong hop le
    return tu;
}

int nhap_so(const string& loi_nhac, int nho_nhat = 1, int lon_nhat = INT_MAX) {
    while (true) {
        istringstream in(nhap_chuoi(loi_nhac));
        int x;
        char du;
        if (in >> x && !(in >> du) && x >= nho_nhat && x <= lon_nhat) return x;
        cout << "Vui long nhap so nguyen tu " << nho_nhat;
        if (lon_nhat != INT_MAX) cout << " den " << lon_nhat;
        cout << "!\n";
    }
}

char nhap_kich_thuoc() {
    while (true) {
        string s = nhap_chuoi("Kich thuoc (S/M/L): ");
        if (s == "S" || s == "M" || s == "L") return s[0];
        cout << "Kich thuoc khong hop le!\n";
    }
}

const int SO_LOAI = 3;
const string TEN_LOAI[SO_LOAI] = {"Car", "Motorcycle", "Bicycle"};

int chon_loai() {
    return nhap_so("Loai xe (1. Car, 2. Motorcycle, 3. Bicycle): ", 1, SO_LOAI);
}

// Noi DUY NHAT phai chon loai xe: luc tao doi tuong
phuong_tien* tao_xe(int loai, int ma) {
    int gio = nhap_so("Gio vao (0-23): ", 0, 23);
    int tg = nhap_so("Thoi luong (1-23): ", 1, 23);
    switch (loai) {
        case 1: {
            int cho = nhap_so("So cho ngoi: ");
            return new o_to(ma, gio, tg, cho);
        }
        case 2: {
            int dung_tich = nhap_so("Dung tich (cc): ");
            return new xe_may(ma, gio, tg, dung_tich);
        }
        default: {
            bool xe_dien = nhap_so("Xe dap dien? (1. Co, 0. Khong): ", 0, 1) == 1;
            return new xe_dap(ma, gio, tg, xe_dien);
        }
    }
}

// ===================== GIAO DIEN HE THONG =====================
class giao_dien {
private:
    bai_xe** ds_bai;
    int suc_chua_he_thong;
    int so_bai;

    void giai_phong();
    void hoan_doi(giao_dien& khac);
    int tim_bai(int ma) const;
    bool trung_ma_xe(int ma) const;
    bool chua_co_bai() const;
    int chon_bai() const;

    void tao_bai();
    void them_xe();
    void xoa_bai();
    void lay_xe_ra();
    void hien_thi_tat_ca() const;
    void hien_thi_mot_bai() const;
    void liet_ke_theo_loai() const;
    void bao_cao_phi() const;

public:
    giao_dien();
    ~giao_dien();
    giao_dien(const giao_dien& khac);
    giao_dien& operator=(const giao_dien& khac);
    void mo_rong_he_thong(int suc_chua_moi);
    void chay_menu();
};

giao_dien::giao_dien()
    : ds_bai(nullptr), suc_chua_he_thong(5), so_bai(0) {
    ds_bai = new bai_xe*[suc_chua_he_thong]();
}

void giao_dien::giai_phong() {
    for (int i = 0; i < so_bai; i++)
        delete ds_bai[i];
    delete[] ds_bai;
    ds_bai = nullptr;
    so_bai = 0;
    suc_chua_he_thong = 0;
}

giao_dien::~giao_dien() { giai_phong(); }

giao_dien::giao_dien(const giao_dien& khac)
    : ds_bai(nullptr), suc_chua_he_thong(khac.suc_chua_he_thong), so_bai(0) {
    ds_bai = new bai_xe*[suc_chua_he_thong]();
    try {
        for (; so_bai < khac.so_bai; so_bai++)
            ds_bai[so_bai] =
                new bai_xe(*khac.ds_bai[so_bai]);
    } catch (...) {
        giai_phong();
        throw;
    }
}

void giao_dien::hoan_doi(giao_dien& khac) {
    swap(ds_bai, khac.ds_bai);
    swap(suc_chua_he_thong, khac.suc_chua_he_thong);
    swap(so_bai, khac.so_bai);
}

giao_dien& giao_dien::operator=(const giao_dien& khac) {
    if (this != &khac) {
        giao_dien ban_sao(khac);
        hoan_doi(ban_sao);
    }
    return *this;
}

void giao_dien::mo_rong_he_thong(int suc_chua_moi) {
    if (suc_chua_moi <= 0 || suc_chua_moi < so_bai) return;
    bai_xe** moi = new bai_xe*[suc_chua_moi]();
    copy(ds_bai, ds_bai + so_bai, moi);
    delete[] ds_bai;
    ds_bai = moi;
    suc_chua_he_thong = suc_chua_moi;
}

int giao_dien::tim_bai(int ma) const {
    for (int i = 0; i < so_bai; i++)
        if (ds_bai[i]->lay_ma_bai() == ma) return i;
    return -1;
}

bool giao_dien::trung_ma_xe(int ma) const {
    for (int i = 0; i < so_bai; i++)
        if (ds_bai[i]->chua(ma)) return true;
    return false;
}

bool giao_dien::chua_co_bai() const {
    if (so_bai == 0) cout << "Chua co bai do!\n";
    return so_bai == 0;
}

int giao_dien::chon_bai() const {
    if (chua_co_bai()) return -1;
    int vt = tim_bai(nhap_so("Ma bai: "));
    if (vt == -1) cout << "Khong tim thay bai do!\n";
    return vt;
}

void giao_dien::tao_bai() {
    int ma = nhap_so("Ma bai: ");
    if (tim_bai(ma) != -1) {
        cout << "Ma bai da ton tai!\n";
        return;
    }
    char kt = nhap_kich_thuoc();
    if (so_bai == suc_chua_he_thong) mo_rong_he_thong(suc_chua_he_thong * 2);
    ds_bai[so_bai] = new bai_xe(ma, kt);
    so_bai++;
    cout << "Da tao bai " << ma << "\n";
}

void giao_dien::them_xe() {
    int vt = chon_bai();
    if (vt == -1) return;

    int ma = nhap_so("Ma xe: ");
    if (trung_ma_xe(ma)) {
        cout << "Ma xe da ton tai!\n";
        return;
    }
    phuong_tien* xe_moi = tao_xe(chon_loai(), ma);
    double phi = xe_moi->tinh_phi();
    int suc_chua_cu = ds_bai[vt]->lay_suc_chua();
    ds_bai[vt]->them_xe(xe_moi);
    if (ds_bai[vt]->lay_suc_chua() > suc_chua_cu)
        cout << "Bai day, mo rong suc chua: " << suc_chua_cu << " -> "
             << ds_bai[vt]->lay_suc_chua() << "\n";
    cout << "Da them xe " << ma << " | Phi: $"
         << fixed << setprecision(2) << phi << "\n";
}

void giao_dien::xoa_bai() {
    int vt = chon_bai();
    if (vt == -1) return;
    delete ds_bai[vt];
    for (int i = vt; i < so_bai - 1; i++)
        ds_bai[i] = ds_bai[i + 1];
    ds_bai[--so_bai] = nullptr;
    cout << "Da xoa bai do!\n";
}

void giao_dien::lay_xe_ra() {
    int vt = chon_bai();
    if (vt == -1) return;
    if (ds_bai[vt]->lay_xe_ra(nhap_so("Ma xe can lay ra: ")))
        cout << "Da lay xe ra!\n";
    else
        cout << "Khong tim thay xe!\n";
}

void giao_dien::hien_thi_tat_ca() const {
    if (chua_co_bai()) return;
    for (int i = 0; i < so_bai; i++)
        ds_bai[i]->hien_thi_bai();
}

void giao_dien::hien_thi_mot_bai() const {
    int vt = chon_bai();
    if (vt != -1) ds_bai[vt]->hien_thi_bai();
}

void giao_dien::liet_ke_theo_loai() const {
    string loai = TEN_LOAI[chon_loai() - 1];
    int dem = 0;
    for (int i = 0; i < so_bai; i++)
        dem += ds_bai[i]->hien_thi_theo_loai(loai);
    if (dem == 0) cout << "Khong co xe thuoc loai nay!\n";
    else cout << "Tong: " << dem << " xe\n";
}

void giao_dien::bao_cao_phi() const {
    map<string, thong_ke_phi> bang_phi;
    for (int i = 0; i < so_bai; i++)
        ds_bai[i]->gom_phi(bang_phi);

    for (int l = 0; l < SO_LOAI; l++) {
        const thong_ke_phi& s = bang_phi[TEN_LOAI[l]];
        cout << TEN_LOAI[l] << ": ";
        if (s.dem == 0)
            cout << "khong co xe\n";
        else
            cout << s.dem << " xe | TB: $"
                 << fixed << setprecision(2) << s.tong / s.dem << "\n";
    }
}

void giao_dien::chay_menu() {
    while (true) {
        cout << "\n===== QUAN LY BAI DO XE =====\n"
                "1. Tao bai do\n"
                "2. Them xe\n"
                "3. Xoa bai do\n"
                "4. Lay xe ra\n"
                "5. Hien thi tat ca bai do\n"
                "6. Hien thi xe theo bai\n"
                "7. Liet ke xe theo loai\n"
                "8. Bao cao phi trung binh\n"
                "9. Thoat\n";
        switch (nhap_so("Chon: ", 1, 9)) {
            case 1: tao_bai(); break;
            case 2: them_xe(); break;
            case 3: xoa_bai(); break;
            case 4: lay_xe_ra(); break;
            case 5: hien_thi_tat_ca(); break;
            case 6: hien_thi_mot_bai(); break;
            case 7: liet_ke_theo_loai(); break;
            case 8: bao_cao_phi(); break;
            case 9:
                cout << "Ket thuc chuong trinh!\n";
                return;
        }
    }
}

int main() {
    try {
        giao_dien he_thong;
        he_thong.chay_menu();
    } catch (const het_du_lieu&) {
        cout << "\nKet thuc nhap lieu.\n";      // sys da duoc huy
    }
    return 0;
}
