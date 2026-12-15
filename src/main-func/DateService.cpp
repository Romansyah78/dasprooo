#include "DateService.h"
#include <cstdio>

using namespace std;

string DateService::ambilTanggalHariIni() {
    time_t now = time(nullptr);
    tm* localTime = localtime(&now);

    char buffer[11];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d", localTime);

    return string(buffer);
}

bool DateService::tanggalValid(const string& tanggal) {
    if (tanggal.length() != 10 || tanggal[4] != '-' || tanggal[7] != '-') {
        return false;
    }

    int year, month, day;
    if (sscanf(tanggal.c_str(), "%4d-%2d-%2d", &year, &month, &day) != 3) {
        return false;
    }

    if (year < 1900 || month < 1 || month > 12 || day < 1) {
        return false;
    }

    int daysInMonth[] = { 31, (year % 4 == 0 && (year % 100 != 0 || year % 400 == 0)) ? 29 : 28,31, 30, 31, 30, 31, 31, 30, 31, 30, 31 };

    return day <= daysInMonth[month - 1];
}

string DateService::tambahHari(const string& tanggal, int jumlahHari) {
    tm timeStruct = {};
    sscanf(tanggal.c_str(), "%4d-%2d-%2d", &timeStruct.tm_year, &timeStruct.tm_mon, &timeStruct.tm_mday);
    timeStruct.tm_year -= 1900;
    timeStruct.tm_mon -= 1;

    time_t timeValue = mktime(&timeStruct);
    timeValue += jumlahHari * 24 * 60 * 60;

    tm* newTimeStruct = localtime(&timeValue);

    char buffer[11];
    strftime(buffer, sizeof(buffer), "%Y-%m-%d", newTimeStruct);

    return string(buffer);
}

bool DateService::tanggalSebelum(const string& tanggalA, const string& tanggalB) {
    if (!tanggalValid(tanggalA) || !tanggalValid(tanggalB)) {
        return false;
    }

    return tanggalA < tanggalB;
}