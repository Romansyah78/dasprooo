#ifndef LOGISTRACK_SERVICE_RESULT_H
#define LOGISTRACK_SERVICE_RESULT_H

#include <string>
#include <utility>

using namespace std;

enum class pesanError {
    None,
    InvalidInput,
    NotFound,
    InsufficientStock,
    AlreadyReturned,
    InvalidDate,
    PersistenceError
};

struct ServiceResult {
    bool berhasil;
    pesanError error;
    std::string pesan;
    int idTerkait;

    ServiceResult(
        bool success,
        pesanError errorCode,
        string message,
        int relatedId = -1
    )
        : berhasil(success),
          error(errorCode),
          pesan(std::move(message)),
          idTerkait(relatedId) {}

    explicit operator bool() const noexcept {
        return berhasil;
    }
};

#endif