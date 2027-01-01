#include "shared/bnet_flows.h"

// src: PC_PDB_2019 0x14261e470
bnet::BNetError bnet::DownloadFlow::StartDecrypt()
{
    const CdpKeyResult::Bytes iv = m_key->GetIV();
    if (CryptLibrary::Encryptor::StartDecrypt(m_key->GetKey().data(), m_key->GetKey().size(), iv.data(), m_decryption) !=
        CryptLibrary::EEncryptorErrorCode::Success)
        return BNetError::DecryptionError;
    return BNetError::Success;
}
