# CBNT Tier 3 `ncrypt.dll` Reference (`NCryptExports.h` — `162` exports)

Bottom-up clean-room MSDN-style + Build `10.0.26340.10032` control-flow reference for every exported symbol in `ncrypt.dll` (`CbNt::Layers::NCrypt`).

**Total Documented Entries:** `162` | **Build:** `10.0.26340.10032` (x64 + WoW64 x86 ABI) | **Third-Party Headers:** `0`

---

### `ncrypt!BCryptAddContextFunction`

**Kind:** `Forwarded` | **Ordinal:** `1` | **CC:** `stdcall` | **x86 stack:** `20B` | **Forwards to:** `BCRYPT.BCryptAddContextFunction` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptaddcontextfunction)

[ BCryptAddContextFunction is available for use in the operating systems specified in the Requirements section. It may be altered or unavailable in subsequent versions.] The BCryptAddContextFunction function adds a cryptographic function to the list of functions that are supported by an existing CNG context. (Forwarded directly from `ncrypt!BCryptAddContextFunction` to `BCRYPT.BCryptAddContextFunction`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptAddContextFunction`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptAddContextFunction`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptAddContextFunction(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t dwInterface, const wchar_t* pszFunction, std::uint32_t dwPosition)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwTable` | `std::uint32_t` | `in` | `4/4B` | Identifies the configuration table that the context exists in. This can be one of the following values. |
| 1 | `pszContext` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that contains the identifier of the context to add the function to. |
| 2 | `dwInterface` | `std::uint32_t` | `in` | `4/4B` | Identifies the cryptographic interface to add the function to. This can be one of the following values. |
| 3 | `pszFunction` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that contains the identifier of the cryptographic function to add. |
| 4 | `dwPosition` | `std::uint32_t` | `in` | `4/4B` | Specifies the position in the list at which to insert this function. The function is inserted at this position ahead of any existing functions. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `STATUS_NOT_FOUND`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptAddContextFunction(0U, L"", 0U, L"", 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptAddContextFunctionProvider`

**Kind:** `Forwarded` | **Ordinal:** `2` | **CC:** `stdcall` | **x86 stack:** `24B` | **Forwards to:** `BCRYPT.BCryptAddContextFunctionProvider`

Adds context function provider within the CNG cryptographic; delegates to `bcrypt!ValidateTableId`, `bcrypt!ValidateInterfaceId`, `bcrypt!IoPack_Configuration_ParamBlock`, `bcrypt!SafeAllocaAllocateFromHeap`. (Forwarded directly from `ncrypt!BCryptAddContextFunctionProvider` to `BCRYPT.BCryptAddContextFunctionProvider`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptAddContextFunctionProvider`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptAddContextFunctionProvider`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptAddContextFunctionProvider(std::int32_t value, const std::uint16_t* inputWords, std::int32_t value2, std::uint16_t* outputWords, std::uint16_t* outputWords2, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 1 | `inputWords` | `const std::uint16_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying input words. |
| 2 | `value2` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value2. |
| 3 | `outputWords` | `std::uint16_t*` | `out` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for output words. |
| 4 | `outputWords2` | `std::uint16_t*` | `out` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for output words2. |
| 5 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptAddContextFunctionProvider(0, nullptr, 0, nullptr, nullptr, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptCloseAlgorithmProvider`

**Kind:** `Forwarded` | **Ordinal:** `3` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `BCRYPT.BCryptCloseAlgorithmProvider` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptclosealgorithmprovider)

The BCryptCloseAlgorithmProvider function closes a CNG algorithm provider. Note: Callers targeting Windows 10 and later should consider using CNG Algorithm Pseudo-handles instead of opening and closing CNG algorithm providers. See remarks of the CNG Algorithm Pseudo-handle documentation for restrictions. (Forwarded directly from `ncrypt!BCryptCloseAlgorithmProvider` to `BCRYPT.BCryptCloseAlgorithmProvider`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptCloseAlgorithmProvider`; Reads process state from `PEB` (`NtCurrentPeb()`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptCloseAlgorithmProvider`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptCloseAlgorithmProvider(void* hAlgorithm, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hAlgorithm` | `void*` | `inout` | `8/4B` | A handle that represents the algorithm provider to close. This handle is obtained by calling the BCryptOpenAlgorithmProvider function. |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. No flags are defined for this function. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptCloseAlgorithmProvider(nullptr, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptConfigureContext`

**Kind:** `Forwarded` | **Ordinal:** `4` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `BCRYPT.BCryptConfigureContext` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptconfigurecontext)

[ BCryptConfigureContext is available for use in the operating systems specified in the Requirements section. It may be altered or unavailable in subsequent versions.] The BCryptConfigureContext function sets the configuration information for an existing CNG context. (Forwarded directly from `ncrypt!BCryptConfigureContext` to `BCRYPT.BCryptConfigureContext`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptConfigureContext`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptConfigureContext`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptConfigureContext(std::uint32_t dwTable, const wchar_t* pszContext, const void* pConfig)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwTable` | `std::uint32_t` | `in` | `4/4B` | Identifies the configuration table that the context exists in. This can be one of the following values. |
| 1 | `pszContext` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that contains the identifier of the context to set the configuration information for. |
| 2 | `pConfig` | `const void*` | `in` | `8/4B` | The address of a CRYPT_CONTEXT_CONFIG structure that contains the new context configuration information. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptConfigureContext(0U, L"", nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptConfigureContextFunction`

**Kind:** `Forwarded` | **Ordinal:** `5` | **CC:** `stdcall` | **x86 stack:** `20B` | **Forwards to:** `BCRYPT.BCryptConfigureContextFunction` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptconfigurecontextfunction)

[ BCryptConfigureContextFunction is available for use in the operating systems specified in the Requirements section. It may be altered or unavailable in subsequent versions.] The BCryptConfigureContextFunction function sets the configuration information for the cryptographic function of an existing CNG context. (Forwarded directly from `ncrypt!BCryptConfigureContextFunction` to `BCRYPT.BCryptConfigureContextFunction`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptConfigureContextFunction`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptConfigureContextFunction`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptConfigureContextFunction(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t dwInterface, const wchar_t* pszFunction, const void* pConfig)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwTable` | `std::uint32_t` | `in` | `4/4B` | Identifies the configuration table that the context exists in. This can be one of the following values. |
| 1 | `pszContext` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that contains the identifier of the context to set the cryptographic function configuration information for. |
| 2 | `dwInterface` | `std::uint32_t` | `in` | `4/4B` | Identifies the cryptographic interface to set the function configuration information for. This can be one of the following values. |
| 3 | `pszFunction` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that contains the identifier of the cryptographic function to set the configuration information for. |
| 4 | `pConfig` | `const void*` | `in` | `8/4B` | The address of a CRYPT_CONTEXT_FUNCTION_CONFIG structure that contains the new function configuration information. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptConfigureContextFunction(0U, L"", 0U, L"", nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptCreateContext`

**Kind:** `Forwarded` | **Ordinal:** `6` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `BCRYPT.BCryptCreateContext` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptcreatecontext)

[ BCryptCreateContext is available for use in the operating systems specified in the Requirements section. It may be altered or unavailable in subsequent versions.] The BCryptCreateContext function creates a new CNG configuration context. (Forwarded directly from `ncrypt!BCryptCreateContext` to `BCRYPT.BCryptCreateContext`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptCreateContext`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptCreateContext`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptCreateContext(std::uint32_t dwTable, const wchar_t* pszContext, const void* pConfig)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwTable` | `std::uint32_t` | `in` | `4/4B` | Identifies the configuration table to create the context in. This can be one of the following values. |
| 1 | `pszContext` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that contains the identifier of the context to create. |
| 2 | `pConfig` | `const void*` | `in, opt` | `8/4B` | A pointer to a CRYPT_CONTEXT_CONFIG structure that contains additional configuration data for the new context. This parameter can be NULL if it is not needed. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptCreateContext(0U, L"", nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptCreateHash`

**Kind:** `Forwarded` | **Ordinal:** `7` | **CC:** `stdcall` | **x86 stack:** `28B` | **Forwards to:** `BCRYPT.BCryptCreateHash` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptcreatehash)

The BCryptCreateHash function is called to create a hash or Message Authentication Code (MAC) object. (Forwarded directly from `ncrypt!BCryptCreateHash` to `BCRYPT.BCryptCreateHash`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptCreateHash`; Reads process state from `PEB` (`NtCurrentPeb()`); Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `bcrypt!BCryptCreateHash`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptCreateHash(void* hAlgorithm, void* phHash, std::uint8_t* pbHashObject, std::uint32_t cbHashObject, std::uint8_t* pbSecret, std::uint32_t cbSecret, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hAlgorithm` | `void*` | `inout` | `8/4B` | The handle of an algorithm provider that supports the hash or MAC interface. This handle is obtained by calling the BCryptOpenAlgorithmProvider function, or may be a CNG Algorithm Pseudo-handle. |
| 1 | `phHash` | `void*` | `out` | `8/4B` | A pointer to a BCRYPT_HASH_HANDLE value that receives a handle that represents the hash or MAC object. |
| 2 | `pbHashObject` | `std::uint8_t*` | `out, opt` | `8/4B` | A pointer to a buffer that receives the hash or MAC object. The *cbHashObject* parameter contains the size of this buffer. |
| 3 | `cbHashObject` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the *pbHashObject* buffer. If the value of this parameter is zero and the value of the *pbHashObject* parameter is NULL, the memory for the key object is allocated by this function, and freed by BCryptDestroyHash. |
| 4 | `pbSecret` | `std::uint8_t*` | `in, opt` | `8/4B` | A pointer to a buffer that contains the key to use for a MAC. The *cbSecret* parameter contains the size of this buffer. |
| 5 | `cbSecret` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the *pbSecret* buffer. If no key is used, set this parameter to zero. |
| 6 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Flags that modify the behavior of the function. This can be zero or the following value: \| Value \| Meaning \| \|-------\|---------\| \| BCRYPT_HASH_REUSABLE_FLAG \| Creates a reusable hashing object. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_SUPPORTED`, `STATUS_NO_MEMORY`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptCreateHash(nullptr, nullptr, nullptr, 0U, nullptr, 0U, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptCreateMultiHash`

**Kind:** `Forwarded` | **Ordinal:** `8` | **CC:** `stdcall` | **x86 stack:** `32B` | **Forwards to:** `BCRYPT.BCryptCreateMultiHash` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptcreatemultihash)

The BCryptCreateMultiHash function creates a multi-hash state that allows for the parallel computation of multiple hash operations. (Forwarded directly from `ncrypt!BCryptCreateMultiHash` to `BCRYPT.BCryptCreateMultiHash`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptCreateMultiHash`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptCreateMultiHash`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptCreateMultiHash(void* hAlgorithm, void* phHash, std::uint32_t nHashes, std::uint8_t* pbHashObject, std::uint32_t cbHashObject, std::uint8_t* pbSecret, std::uint32_t cbSecret, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hAlgorithm` | `void*` | `in` | `8/4B` | BCRYPT_ALG_HANDLE* [in, out] The algorithm handle used for all of the hash states in the multi-hash array. |
| 1 | `phHash` | `void*` | `out` | `8/4B` | BCRYPT_HASH_HANDLE [out] A pointer to a BCRYPT_HASH_HANDLE value that receives a handle that represents the multi-hash state. |
| 2 | `nHashes` | `std::uint32_t` | `in` | `4/4B` | ULONG* [in] The number of elements in the array. The multi-hash state that this function creates is able to perform parallel computations on *nHashes* different hash states. |
| 3 | `pbHashObject` | `std::uint8_t*` | `inout` | `8/4B` | PUCHAR* [out] A pointer to a buffer that receives the multi-hash state. The size can be calculated from the cbPerObject and cbPerElement members of the BCRYPT_MULTI_OBJECT_LENGTH_STRUCT structure. |
| 4 | `cbHashObject` | `std::uint32_t` | `in` | `4/4B` | ULONG* [in] The size of the *pbHashObject* buffer, or zero (0) if *pbHashObject* is NULL. |
| 5 | `pbSecret` | `std::uint8_t*` | `in` | `8/4B` | PUCHAR* [in] A pointer to a buffer that contains the key to use for the hash or MAC. |
| 6 | `cbSecret` | `std::uint32_t` | `in` | `4/4B` | ULONG* [in] The size, in bytes, of the *pbSecret* buffer. If no key is used, set this parameter to zero (0). |
| 7 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | ULONG* [in] Flags that modify the behavior of the function. This can be zero or the values below. |

- **Returns:** Returns a status code that indicates the success or failure of the function. If the method succeeds, it will return STATUS_SUCCESS. For other NTSTATUS values, see NTSTATUS Values.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_SUPPORTED`, `STATUS_BUFFER_TOO_SMALL`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptCreateMultiHash(nullptr, nullptr, 0U, nullptr, 0U, nullptr, 0U, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptDecapsulate`

**Kind:** `Forwarded` | **Ordinal:** `9` | **CC:** `stdcall` | **Forwards to:** `BCRYPT.BCryptDecapsulate` | **Min Build:** `26340` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptdecapsulate)

Performs the Decapsulation operation of a KEM algorithm, decrypting a ciphertext and returning the shared secret key. (Forwarded directly from `ncrypt!BCryptDecapsulate` to `BCRYPT.BCryptDecapsulate`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptDecapsulate`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptDecapsulate`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptDecapsulate(void* hKey, std::uint8_t* pbCipherText, std::uint32_t cbCipherText, std::uint8_t* pbSecretKey, std::uint32_t cbSecretKey, std::uint32_t* pcbSecretKey, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hKey` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing key storage. |
| 1 | `pbCipherText` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing pb cipher text storage. |
| 2 | `cbCipherText` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of cipher text. |
| 3 | `pbSecretKey` | `std::uint8_t*` | `in, opt` | `8/4B` | Pointer (`std::uint8_t*`) referencing pb secret key storage. |
| 4 | `cbSecretKey` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of secret key. |
| 5 | `pcbSecretKey` | `std::uint32_t*` | `in, opt` | `8/4B` | Pointer (`std::uint32_t*`) referencing secret key storage. |
| 6 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `STATUS_NOT_SUPPORTED`, `STATUS_INVALID_HANDLE`
```cpp
std::uint32_t pcbSecretKeyVal{};
const auto res = CbNt::Layers::NCrypt::InvokeBCryptDecapsulate(nullptr, nullptr, 0U, nullptr, 0U, &pcbSecretKeyVal, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptDecrypt`

**Kind:** `Forwarded` | **Ordinal:** `10` | **CC:** `stdcall` | **x86 stack:** `40B` | **Forwards to:** `BCRYPT.BCryptDecrypt` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptdecrypt)

The BCryptDecrypt function decrypts a block of data. (Forwarded directly from `ncrypt!BCryptDecrypt` to `BCRYPT.BCryptDecrypt`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptDecrypt`; Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptDecrypt`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptDecrypt(void* hKey, std::uint8_t* pbInput, std::uint32_t cbInput, void* pPaddingInfo, std::uint8_t* pbIV, std::uint32_t cbIV, std::uint8_t* pbOutput, std::uint32_t cbOutput, std::uint32_t* pcbResult, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hKey` | `void*` | `inout` | `8/4B` | The handle of the key to use to decrypt the data. This handle is obtained from one of the key creation functions, such as BCryptGenerateSymmetricKey , BCryptGenerateKeyPair , or BCryptImportKey . |
| 1 | `pbInput` | `std::uint8_t*` | `in` | `8/4B` | The address of a buffer that contains the ciphertext to be decrypted. The cbInput parameter contains the size of the ciphertext to decrypt. For more information, see Remarks. |
| 2 | `cbInput` | `std::uint32_t` | `in` | `4/4B` | The number of bytes in the pbInput buffer to decrypt. |
| 3 | `pPaddingInfo` | `void*` | `in, opt` | `8/4B` | A pointer to a structure that contains padding information. This parameter is only used with asymmetric keys and authenticated encryption modes. |
| 4 | `pbIV` | `std::uint8_t*` | `inout, opt` | `8/4B` | The address of a buffer that contains the initialization vector (IV) to use during decryption. |
| 5 | `cbIV` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the pbIV buffer. |
| 6 | `pbOutput` | `std::uint8_t*` | `out, opt` | `8/4B` | The address of a buffer to receive the plaintext produced by this function. The cbOutput parameter contains the size of this buffer. |
| 7 | `cbOutput` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the pbOutput buffer. This parameter is ignored if the pbOutput parameter is NULL . |
| 8 | `pcbResult` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a ULONG variable to receive the number of bytes copied to the pbOutput buffer. If pbOutput is NULL , this receives the size, in bytes, required for the plaintext. |
| 9 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. The allowed set of flags depends on the type of key specified by the hKey parameter. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_AUTH_TAG_MISMATCH`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_INVALID_BUFFER_SIZE`, `STATUS_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_SUPPORTED`, `STATUS_INTEGER_OVERFLOW`, `STATUS_NO_MEMORY`
```cpp
std::uint32_t pcbResultVal{};
const auto res = CbNt::Layers::NCrypt::InvokeBCryptDecrypt(nullptr, nullptr, 0U, nullptr, nullptr, 0U, nullptr, 0U, &pcbResultVal, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptDeleteContext`

**Kind:** `Forwarded` | **Ordinal:** `11` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `BCRYPT.BCryptDeleteContext` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptdeletecontext)

[ BCryptDeleteContext is available for use in the operating systems specified in the Requirements section. It may be altered or unavailable in subsequent versions.] The BCryptDeleteContext function deletes an existing CNG configuration context. (Forwarded directly from `ncrypt!BCryptDeleteContext` to `BCRYPT.BCryptDeleteContext`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptDeleteContext`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptDeleteContext`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptDeleteContext(std::uint32_t dwTable, const wchar_t* pszContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwTable` | `std::uint32_t` | `in` | `4/4B` | Identifies the configuration table to delete the context from. This can be one of the following values. |
| 1 | `pszContext` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that contains the identifier of the context to delete. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptDeleteContext(0U, L"");
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptDeriveKey`

**Kind:** `Forwarded` | **Ordinal:** `12` | **CC:** `stdcall` | **x86 stack:** `28B` | **Forwards to:** `BCRYPT.BCryptDeriveKey` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptderivekey)

The BCryptDeriveKey function derives a key from a BCRYPT_SECRET_HANDLE. This is typically done as part of a secret agreement procedure. For key derivation from a secret directly provided by the caller, see BCryptKeyDerivation. (Forwarded directly from `ncrypt!BCryptDeriveKey` to `BCRYPT.BCryptDeriveKey`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptDeriveKey`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptDeriveKey`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptDeriveKey(void* hSharedSecret, const wchar_t* pwszKDF, void* pParameterList, std::uint8_t* pbDerivedKey, std::uint32_t cbDerivedKey, std::uint32_t* pcbResult, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hSharedSecret` | `void*` | `in` | `8/4B` | The secret handle to create the key from. This handle is obtained from the BCryptSecretAgreement function. |
| 1 | `pwszKDF` | `const wchar_t*` | `in, opt` | `8/4B` | A pointer to a null-terminated Unicode string that identifies the *key derivation function* (KDF) to use to derive the key. |
| 2 | `pParameterList` | `void*` | `in, opt` | `8/4B` | The address of a BCryptBufferDesc structure that contains the KDF parameters. This parameter is optional and can be NULL if it is not needed. |
| 3 | `pbDerivedKey` | `std::uint8_t*` | `out, opt` | `8/4B` | The address of a buffer that receives the key. The *cbDerivedKey* parameter contains the size of this buffer. If this parameter is NULL, this function will place the required size, in bytes, in the ULONG pointed to by the *pcbResult* parameter. |
| 4 | `cbDerivedKey` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the *pbDerivedKey* buffer. |
| 5 | `pcbResult` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a ULONG that receives the number of bytes that were copied to the *pbDerivedKey* buffer. If the *pbDerivedKey* parameter is NULL, this function will place the required size, in bytes, in the ULONG pointed to by this parameter. |
| 6 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. This can be zero or the following value: \| Value \| Meaning \| \| ----- \| ------- \| \| KDF_USE_SECRET_AS_HMAC_KEY_FLAG \| The value in *hSharedSecret* will also serve as the HMAC key. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following: | Return code | Description | |-------------|-------------| | STATUS_SUCCESS | The function was successful.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INTERNAL_ERROR`, `STATUS_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pcbResultVal{};
const auto res = CbNt::Layers::NCrypt::InvokeBCryptDeriveKey(nullptr, L"", nullptr, nullptr, 0U, &pcbResultVal, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptDeriveKeyCapi`

**Kind:** `Forwarded` | **Ordinal:** `13` | **CC:** `stdcall` | **x86 stack:** `20B` | **Forwards to:** `BCRYPT.BCryptDeriveKeyCapi` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptderivekeycapi)

The BCryptDeriveKeyCapi function derives a key from a hash value. This function is provided as a helper function to assist in migrating legacy Cryptography API (CAPI)–based applications to use Cryptography API: Next Generation (CNG). (Forwarded directly from `ncrypt!BCryptDeriveKeyCapi` to `BCRYPT.BCryptDeriveKeyCapi`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptDeriveKeyCapi`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptDeriveKeyCapi`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptDeriveKeyCapi(void* hHash, void* hTargetAlg, std::uint8_t* pbDerivedKey, std::uint32_t cbDerivedKey, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hHash` | `void*` | `in` | `8/4B` | The handle of the hash object. The handle is obtained by calling the BCryptCreateHash function. When you have finished using the handle, you must free it by calling the BCryptDestroyHash function. |
| 1 | `hTargetAlg` | `void*` | `in, opt` | `8/4B` | The handle of the algorithm object. This can be an ALG_ID value that is compatible with the CryptDeriveKey function. Note Limitations in CAPI and key expansion prevent the use of any hash algorithm that generates an output that is larger than 512 bits. |
| 2 | `pbDerivedKey` | `std::uint8_t*` | `out` | `8/4B` | A pointer to the buffer that receives the derived key. |
| 3 | `cbDerivedKey` | `std::uint32_t` | `in` | `4/4B` | The size, in characters, of the derived key pointed to by the pbDerivedKey parameter. |
| 4 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | This parameter is reserved and must be set to zero. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_NOT_SUPPORTED`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptDeriveKeyCapi(nullptr, nullptr, nullptr, 0U, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptDeriveKeyPBKDF2`

**Kind:** `Forwarded` | **Ordinal:** `14` | **CC:** `stdcall` | **x86 stack:** `40B` | **Forwards to:** `BCRYPT.BCryptDeriveKeyPBKDF2` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptderivekeypbkdf2)

The BCryptDeriveKeyPBKDF2 function derives a key from a hash value by using the PBKDF2 key derivation algorithm as defined by RFC 2898 . (Forwarded directly from `ncrypt!BCryptDeriveKeyPBKDF2` to `BCRYPT.BCryptDeriveKeyPBKDF2`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptDeriveKeyPBKDF2`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptDeriveKeyPBKDF2`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptDeriveKeyPBKDF2(void* hPrf, std::uint8_t* pbPassword, std::uint32_t cbPassword, std::uint8_t* pbSalt, std::uint32_t cbSalt, std::uint64_t cIterations, std::uint8_t* pbDerivedKey, std::uint32_t cbDerivedKey, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hPrf` | `void*` | `in` | `8/4B` | The handle of an algorithm provider that provides the pseudo-random function. This should be an algorithm provider that performs a Message Authentication Code computation. |
| 1 | `pbPassword` | `std::uint8_t*` | `in, opt` | `8/4B` | A pointer to a buffer that contains the password parameter for the PBKDF2 key derivation algorithm. Note Any secret information used in the key derivation should be passed in this buffer. |
| 2 | `cbPassword` | `std::uint32_t` | `in` | `4/4B` | The length, in bytes, of the data in the buffer pointed to by the pbPassword parameter. |
| 3 | `pbSalt` | `std::uint8_t*` | `in, opt` | `8/4B` | A pointer to a buffer that contains the salt argument for the PBKDF2 key derivation algorithm. Note Any information that is not secret and that is used in the key derivation should be passed in this buffer. |
| 4 | `cbSalt` | `std::uint32_t` | `in` | `4/4B` | The length, in bytes, of the salt argument pointed to by the pbSalt parameter. |
| 5 | `cIterations` | `std::uint64_t` | `in` | `8/8B` | The iteration count for the PBKDF2 key derivation algorithm. |
| 6 | `pbDerivedKey` | `std::uint8_t*` | `out` | `8/4B` | A pointer to a buffer that receives the derived key. |
| 7 | `cbDerivedKey` | `std::uint32_t` | `in` | `4/4B` | The length, in bytes, of the derived key returned in the buffer pointed to by the pbDerivedKey parameter. |
| 8 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | This parameter is reserved and must be set to zero. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `STATUS_BUFFER_TOO_SMALL`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptDeriveKeyPBKDF2(nullptr, nullptr, 0U, nullptr, 0U, 0ULL, nullptr, 0U, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptDestroyHash`

**Kind:** `Forwarded` | **Ordinal:** `15` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `BCRYPT.BCryptDestroyHash` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptdestroyhash)

The BCryptDestroyHash function destroys a hash or Message Authentication Code (MAC) object. (Forwarded directly from `ncrypt!BCryptDestroyHash` to `BCRYPT.BCryptDestroyHash`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptDestroyHash`; Reads process state from `PEB` (`NtCurrentPeb()`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptDestroyHash`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptDestroyHash(void* hHash)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hHash` | `void*` | `inout` | `8/4B` | The handle of the hash or MAC object to destroy. This handle is obtained by using the BCryptCreateHash function. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following: | Return code | Description | |-------------|-------------| | STATUS_SUCCESS | The function was successful.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptDestroyHash(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptDestroyKey`

**Kind:** `Forwarded` | **Ordinal:** `16` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `BCRYPT.BCryptDestroyKey` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptdestroykey)

The BCryptDestroyKey function destroys a key. (Forwarded directly from `ncrypt!BCryptDestroyKey` to `BCRYPT.BCryptDestroyKey`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptDestroyKey`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptDestroyKey`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptDestroyKey(void* hKey)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hKey` | `void*` | `inout` | `8/4B` | The handle of the key to destroy. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptDestroyKey(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptDestroySecret`

**Kind:** `Forwarded` | **Ordinal:** `17` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `BCRYPT.BCryptDestroySecret` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptdestroysecret)

The BCryptDestroySecret function destroys a secret agreement handle that was created by using the BCryptSecretAgreement function. (Forwarded directly from `ncrypt!BCryptDestroySecret` to `BCRYPT.BCryptDestroySecret`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptDestroySecret`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptDestroySecret`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptDestroySecret(void* hSecret)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hSecret` | `void*` | `in` | `8/4B` | The BCRYPT_SECRET_HANDLE to be destroyed. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptDestroySecret(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptDuplicateHash`

**Kind:** `Forwarded` | **Ordinal:** `18` | **CC:** `stdcall` | **x86 stack:** `20B` | **Forwards to:** `BCRYPT.BCryptDuplicateHash` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptduplicatehash)

The BCryptDuplicateHash function duplicates an existing hash or Message Authentication Code (MAC) object. The duplicate object contains all state and data contained in the original object at the point of duplication. (Forwarded directly from `ncrypt!BCryptDuplicateHash` to `BCRYPT.BCryptDuplicateHash`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptDuplicateHash`; Reads process state from `PEB` (`NtCurrentPeb()`); Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `bcrypt!BCryptDuplicateHash`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptDuplicateHash(void* hHash, void* phNewHash, std::uint8_t* pbHashObject, std::uint32_t cbHashObject, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hHash` | `void*` | `in` | `8/4B` | The handle of the hash or MAC object to duplicate. |
| 1 | `phNewHash` | `void*` | `out` | `8/4B` | A pointer to a BCRYPT_HASH_HANDLE value that receives the handle that represents the duplicate hash or MAC object. |
| 2 | `pbHashObject` | `std::uint8_t*` | `out, opt` | `8/4B` | A pointer to a buffer that receives the duplicate hash or MAC object. The *cbHashObject* parameter contains the size of this buffer. |
| 3 | `cbHashObject` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the *pbHashObject* buffer. If the value of this parameter is zero and the value of the *pbHashObject* parameter is NULL, the memory for the key object is allocated by this function, and freed by BCryptDestroyHash. |
| 4 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. No flags are currently defined, so this parameter should be zero. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptDuplicateHash(nullptr, nullptr, nullptr, 0U, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptDuplicateKey`

**Kind:** `Forwarded` | **Ordinal:** `19` | **CC:** `stdcall` | **x86 stack:** `20B` | **Forwards to:** `BCRYPT.BCryptDuplicateKey` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptduplicatekey)

The BCryptDuplicateKey function creates a duplicate of a symmetric key . (Forwarded directly from `ncrypt!BCryptDuplicateKey` to `BCRYPT.BCryptDuplicateKey`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptDuplicateKey`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptDuplicateKey`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptDuplicateKey(void* hKey, void* phNewKey, std::uint8_t* pbKeyObject, std::uint32_t cbKeyObject, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hKey` | `void*` | `in` | `8/4B` | The handle of the key to duplicate. This must be a handle to a symmetric key. |
| 1 | `phNewKey` | `void*` | `out` | `8/4B` | A pointer to a BCRYPT_KEY_HANDLE variable that receives the handle of the duplicate key. |
| 2 | `pbKeyObject` | `std::uint8_t*` | `out, opt` | `8/4B` | An *optional* pointer to a buffer that receives the duplicate key object. The cbKeyObject parameter contains the size of this buffer. |
| 3 | `cbKeyObject` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the pbKeyObject buffer. If the value of this parameter is zero and the value of the pbKeyObject parameter is NULL , the memory for the duplicate key object is allocated by this function and freed by BCryptDestroyKey . |
| 4 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. No flags are currently defined, so this parameter should be zero. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptDuplicateKey(nullptr, nullptr, nullptr, 0U, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptEncapsulate`

**Kind:** `Forwarded` | **Ordinal:** `20` | **CC:** `stdcall` | **Forwards to:** `BCRYPT.BCryptEncapsulate` | **Min Build:** `26340` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptencapsulate)

Uses a key encapsulation mechanism (KEM) to generate a shared secret key and encrypt it to produce a KEM ciphertext. (Forwarded directly from `ncrypt!BCryptEncapsulate` to `BCRYPT.BCryptEncapsulate`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptEncapsulate`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptEncapsulate`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptEncapsulate(void* hKey, std::uint8_t* pbSecretKey, std::uint32_t cbSecretKey, std::uint32_t* pcbSecretKey, std::uint8_t* pbCipherText, std::uint32_t cbCipherText, std::uint32_t* pcbCipherText, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hKey` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing key storage. |
| 1 | `pbSecretKey` | `std::uint8_t*` | `in, opt` | `8/4B` | Pointer (`std::uint8_t*`) referencing pb secret key storage. |
| 2 | `cbSecretKey` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of secret key. |
| 3 | `pcbSecretKey` | `std::uint32_t*` | `in, opt` | `8/4B` | Pointer (`std::uint32_t*`) referencing secret key storage. |
| 4 | `pbCipherText` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing pb cipher text storage. |
| 5 | `cbCipherText` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of cipher text. |
| 6 | `pcbCipherText` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing cipher text storage. |
| 7 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `STATUS_NOT_SUPPORTED`, `STATUS_INVALID_HANDLE`
```cpp
std::uint32_t pcbSecretKeyVal{};
std::uint32_t pcbCipherTextVal{};
const auto res = CbNt::Layers::NCrypt::InvokeBCryptEncapsulate(nullptr, nullptr, 0U, &pcbSecretKeyVal, nullptr, 0U, &pcbCipherTextVal, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptEncrypt`

**Kind:** `Forwarded` | **Ordinal:** `21` | **CC:** `stdcall` | **x86 stack:** `40B` | **Forwards to:** `BCRYPT.BCryptEncrypt` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptencrypt)

The BCryptEncrypt function encrypts a block of data. (Forwarded directly from `ncrypt!BCryptEncrypt` to `BCRYPT.BCryptEncrypt`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptEncrypt`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptEncrypt`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptEncrypt(void* hKey, std::uint8_t* pbInput, std::uint32_t cbInput, void* pPaddingInfo, std::uint8_t* pbIV, std::uint32_t cbIV, std::uint8_t* pbOutput, std::uint32_t cbOutput, std::uint32_t* pcbResult, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hKey` | `void*` | `inout` | `8/4B` | The handle of the key to use to encrypt the data. This handle is obtained from one of the key creation functions, such as BCryptGenerateSymmetricKey , BCryptGenerateKeyPair , or BCryptImportKey . |
| 1 | `pbInput` | `std::uint8_t*` | `in` | `8/4B` | The address of a buffer that contains the plaintext to be encrypted. The cbInput parameter contains the size of the plaintext to encrypt. For more information, see Remarks. |
| 2 | `cbInput` | `std::uint32_t` | `in` | `4/4B` | The number of bytes in the pbInput buffer to encrypt. |
| 3 | `pPaddingInfo` | `void*` | `in, opt` | `8/4B` | A pointer to a structure that contains padding information. This parameter is only used with asymmetric keys and authenticated encryption modes. |
| 4 | `pbIV` | `std::uint8_t*` | `inout, opt` | `8/4B` | The address of a buffer that contains the initialization vector (IV) to use during encryption. |
| 5 | `cbIV` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the pbIV buffer. |
| 6 | `pbOutput` | `std::uint8_t*` | `out, opt` | `8/4B` | The address of the buffer that receives the ciphertext produced by this function. |
| 7 | `cbOutput` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the pbOutput buffer. This parameter is ignored if the pbOutput parameter is NULL . |
| 8 | `pcbResult` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a ULONG variable that receives the number of bytes copied to the pbOutput buffer. If pbOutput is NULL , this receives the size, in bytes, required for the ciphertext. |
| 9 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. The allowed set of flags depends on the type of key specified by the hKey parameter. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_INVALID_BUFFER_SIZE`, `STATUS_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_SUPPORTED`, `STATUS_NO_MEMORY`
```cpp
std::uint32_t pcbResultVal{};
const auto res = CbNt::Layers::NCrypt::InvokeBCryptEncrypt(nullptr, nullptr, 0U, nullptr, nullptr, 0U, nullptr, 0U, &pcbResultVal, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptEnumAlgorithms`

**Kind:** `Forwarded` | **Ordinal:** `22` | **CC:** `stdcall` | **x86 stack:** `16B` | **Forwards to:** `BCRYPT.BCryptEnumAlgorithms` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptenumalgorithms)

The BCryptEnumAlgorithms function gets a list of the registered algorithm identifiers. (Forwarded directly from `ncrypt!BCryptEnumAlgorithms` to `BCRYPT.BCryptEnumAlgorithms`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptEnumAlgorithms`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptEnumAlgorithms`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptEnumAlgorithms(std::uint32_t dwAlgOperations, std::uint32_t* pAlgCount, void** ppAlgList, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwAlgOperations` | `std::uint32_t` | `in` | `4/4B` | A value that specifies the algorithm operation types to include in the enumeration. This can be a combination of one or more of the following values. |
| 1 | `pAlgCount` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a ULONG variable to receive the number of elements in the ppAlgList array. |
| 2 | `ppAlgList` | `void**` | `out` | `8/4B` | The address of a BCRYPT_ALGORITHM_IDENTIFIER structure pointer to receive the array of registered algorithm identifiers. This pointer must be passed to the BCryptFreeBuffer function when it is no longer needed. |
| 3 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. No flags are defined for this function. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_NOT_FOUND`, `STATUS_REPARSE_GLOBAL`, `STATUS_ABANDONED`, `STATUS_INTERNAL_ERROR`, `STATUS_BUFFER_OVERFLOW`
```cpp
std::uint32_t pAlgCountVal{};
void* ppAlgListOut = nullptr;
const auto res = CbNt::Layers::NCrypt::InvokeBCryptEnumAlgorithms(0U, &pAlgCountVal, &ppAlgListOut, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptEnumContextFunctionProviders`

**Kind:** `Forwarded` | **Ordinal:** `23` | **CC:** `stdcall` | **x86 stack:** `24B` | **Forwards to:** `BCRYPT.BCryptEnumContextFunctionProviders` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptenumcontextfunctionproviders)

The BCryptEnumContextFunctionProviders function obtains the providers for the cryptographic functions for a context in the specified configuration table. (Forwarded directly from `ncrypt!BCryptEnumContextFunctionProviders` to `BCRYPT.BCryptEnumContextFunctionProviders`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptEnumContextFunctionProviders`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptEnumContextFunctionProviders`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptEnumContextFunctionProviders(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t dwInterface, const wchar_t* pszFunction, std::uint32_t* pcbBuffer, void* ppBuffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwTable` | `std::uint32_t` | `in` | `4/4B` | Identifies the configuration table from which to retrieve the context function providers. This can be one of the following values. |
| 1 | `pszContext` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that contains the identifier of the context to enumerate the function providers for. |
| 2 | `dwInterface` | `std::uint32_t` | `in` | `4/4B` | Identifies the cryptographic interface to retrieve the function providers for. This can be one of the following values. |
| 3 | `pszFunction` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that contains the identifier of the function to enumerate the providers for. |
| 4 | `pcbBuffer` | `std::uint32_t*` | `inout` | `8/4B` | The address of a ULONG variable that, on entry, contains the size, in bytes, of the buffer pointed to by ppBuffer . |
| 5 | `ppBuffer` | `void*` | `inout` | `8/4B` | The address of a pointer to a CRYPT_CONTEXT_FUNCTION_PROVIDERS structure that receives the set of context function providers retrieved by this function. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `STATUS_NOT_FOUND`
```cpp
std::uint32_t pcbBufferVal{};
const auto res = CbNt::Layers::NCrypt::InvokeBCryptEnumContextFunctionProviders(0U, L"", 0U, L"", &pcbBufferVal, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptEnumContextFunctions`

**Kind:** `Forwarded` | **Ordinal:** `24` | **CC:** `stdcall` | **x86 stack:** `20B` | **Forwards to:** `BCRYPT.BCryptEnumContextFunctions` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptenumcontextfunctions)

The BCryptEnumContextFunctions function obtains the cryptographic functions for a context in the specified configuration table. (Forwarded directly from `ncrypt!BCryptEnumContextFunctions` to `BCRYPT.BCryptEnumContextFunctions`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptEnumContextFunctions`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptEnumContextFunctions`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptEnumContextFunctions(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t dwInterface, std::uint32_t* pcbBuffer, void* ppBuffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwTable` | `std::uint32_t` | `in` | `4/4B` | Identifies the configuration table from which to retrieve the context functions. This can be one of the following values. |
| 1 | `pszContext` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that contains the identifier of the context to enumerate the functions for. |
| 2 | `dwInterface` | `std::uint32_t` | `in` | `4/4B` | Identifies the cryptographic interface to retrieve the functions for. This can be one of the following values. |
| 3 | `pcbBuffer` | `std::uint32_t*` | `inout` | `8/4B` | The address of a ULONG variable that, on entry, contains the size, in bytes, of the buffer pointed to by ppBuffer . |
| 4 | `ppBuffer` | `void*` | `inout` | `8/4B` | The address of a pointer to a CRYPT_CONTEXT_FUNCTIONS structure that receives the set of context functions retrieved by this function. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `STATUS_NOT_FOUND`, `STATUS_PRIMARY_TRANSPORT_CONNECT_FAILED`, `STATUS_WAIT_1`
```cpp
std::uint32_t pcbBufferVal{};
const auto res = CbNt::Layers::NCrypt::InvokeBCryptEnumContextFunctions(0U, L"", 0U, &pcbBufferVal, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptEnumContexts`

**Kind:** `Forwarded` | **Ordinal:** `25` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `BCRYPT.BCryptEnumContexts` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptenumcontexts)

[ BCryptEnumContexts is available for use in the operating systems specified in the Requirements section. It may be altered or unavailable in subsequent versions.] The BCryptEnumContexts function obtains the identifiers of the contexts in the specified configuration table. (Forwarded directly from `ncrypt!BCryptEnumContexts` to `BCRYPT.BCryptEnumContexts`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptEnumContexts`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptEnumContexts`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptEnumContexts(std::uint32_t dwTable, std::uint32_t* pcbBuffer, void* ppBuffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwTable` | `std::uint32_t` | `in` | `4/4B` | Identifies the configuration table from which to retrieve the contexts. This can be one of the following values. |
| 1 | `pcbBuffer` | `std::uint32_t*` | `inout` | `8/4B` | The address of a ULONG variable that, on entry, contains the size, in bytes, of the buffer pointed to by ppBuffer . |
| 2 | `ppBuffer` | `void*` | `inout` | `8/4B` | The address of a pointer to a CRYPT_CONTEXTS structure that receives the set of contexts retrieved by this function. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_PRIMARY_TRANSPORT_CONNECT_FAILED`, `STATUS_WAIT_1`
```cpp
std::uint32_t pcbBufferVal{};
const auto res = CbNt::Layers::NCrypt::InvokeBCryptEnumContexts(0U, &pcbBufferVal, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptEnumProviders`

**Kind:** `Forwarded` | **Ordinal:** `26` | **CC:** `stdcall` | **x86 stack:** `16B` | **Forwards to:** `BCRYPT.BCryptEnumProviders` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptenumproviders)

The BCryptEnumProviders function obtains all of the CNG providers that support a specified algorithm. (Forwarded directly from `ncrypt!BCryptEnumProviders` to `BCRYPT.BCryptEnumProviders`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptEnumProviders`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptEnumProviders`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptEnumProviders(const wchar_t* pszAlgId, std::uint32_t* pImplCount, void** ppImplList, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszAlgId` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that identifies the algorithm to obtain the providers for. This can be one of the predefined CNG Algorithm Identifiers or another algorithm identifier. |
| 1 | `pImplCount` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a ULONG variable to receive the number of elements in the ppImplList array. |
| 2 | `ppImplList` | `void**` | `out` | `8/4B` | The address of an array of BCRYPT_PROVIDER_NAME structures to receive the collection of providers that support the specified algorithm. |
| 3 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modifies the behavior of this function. There are currently no flags defined, so this parameter must be zero. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_REPARSE_GLOBAL`, `STATUS_ABANDONED`, `STATUS_INTERNAL_ERROR`, `STATUS_BUFFER_OVERFLOW`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`
```cpp
std::uint32_t pImplCountVal{};
void* ppImplListOut = nullptr;
const auto res = CbNt::Layers::NCrypt::InvokeBCryptEnumProviders(L"", &pImplCountVal, &ppImplListOut, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptEnumRegisteredProviders`

**Kind:** `Forwarded` | **Ordinal:** `27` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `BCRYPT.BCryptEnumRegisteredProviders` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptenumregisteredproviders)

The BCryptEnumRegisteredProviders function retrieves information about the registered providers. (Forwarded directly from `ncrypt!BCryptEnumRegisteredProviders` to `BCRYPT.BCryptEnumRegisteredProviders`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptEnumRegisteredProviders`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptEnumRegisteredProviders`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptEnumRegisteredProviders(std::uint32_t* pcbBuffer, void* ppBuffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pcbBuffer` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a ULONG value that, on entry, contains the size, in bytes, of the buffer pointed to by the ppBuffer parameter. |
| 1 | `ppBuffer` | `void*` | `inout` | `8/4B` | A pointer to a buffer pointer that receives a CRYPT_PROVIDERS structure and other data that describes the collection of registered providers. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIMARY_TRANSPORT_CONNECT_FAILED`, `STATUS_WAIT_1`
```cpp
std::uint32_t pcbBufferVal{};
const auto res = CbNt::Layers::NCrypt::InvokeBCryptEnumRegisteredProviders(&pcbBufferVal, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptExportKey`

**Kind:** `Forwarded` | **Ordinal:** `28` | **CC:** `stdcall` | **x86 stack:** `28B` | **Forwards to:** `BCRYPT.BCryptExportKey` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptexportkey)

The BCryptExportKey function exports a key to a memory BLOB that can be persisted for later use. (Forwarded directly from `ncrypt!BCryptExportKey` to `BCRYPT.BCryptExportKey`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptExportKey`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptExportKey`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptExportKey(void* hKey, void* hExportKey, const wchar_t* pszBlobType, std::uint8_t* pbOutput, std::uint32_t cbOutput, std::uint32_t* pcbResult, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hKey` | `void*` | `in` | `8/4B` | The handle of the key to export. |
| 1 | `hExportKey` | `void*` | `in` | `8/4B` | The handle of the key with which to wrap the exported key. Use this parameter when exporting BLOBs of type BCRYPT_AES_WRAP_KEY_BLOB; otherwise, set it to NULL. |
| 2 | `pszBlobType` | `const wchar_t*` | `in` | `8/4B` | A null-terminated Unicode string that contains an identifier that specifies the type of BLOB to export. |
| 3 | `pbOutput` | `std::uint8_t*` | `out` | `8/4B` | The address of a buffer that receives the key BLOB. The *cbOutput* parameter contains the size of this buffer. If this parameter is NULL, this function will place the required size, in bytes, in the ULONG pointed to by the *pcbResult* parameter. |
| 4 | `cbOutput` | `std::uint32_t` | `in` | `4/4B` | Contains the size, in bytes, of the *pbOutput* buffer. |
| 5 | `pcbResult` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a ULONG that receives the number of bytes that were copied to the *pbOutput* buffer. If the *pbOutput* parameter is NULL, this function will place the required size, in bytes, in the ULONG pointed to by this parameter. |
| 6 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. No flags are defined for this function. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pcbResultVal{};
const auto res = CbNt::Layers::NCrypt::InvokeBCryptExportKey(nullptr, nullptr, L"", nullptr, 0U, &pcbResultVal, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptFinalizeKeyPair`

**Kind:** `Forwarded` | **Ordinal:** `29` | **CC:** `stdcall` | **x86 stack:** `8B` | **Forwards to:** `BCRYPT.BCryptFinalizeKeyPair` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptfinalizekeypair)

The BCryptFinalizeKeyPair function completes a public/private key pair . The key cannot be used until this function has been called. After this function has been called, the BCryptSetProperty function can no longer be used for this key. (Forwarded directly from `ncrypt!BCryptFinalizeKeyPair` to `BCRYPT.BCryptFinalizeKeyPair`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptFinalizeKeyPair`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptFinalizeKeyPair`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptFinalizeKeyPair(void* hKey, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hKey` | `void*` | `inout` | `8/4B` | The handle of the key to complete. This handle is obtained by calling the BCryptGenerateKeyPair function. |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. No flags are currently defined, so this parameter should be zero. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptFinalizeKeyPair(nullptr, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptFinishHash`

**Kind:** `Forwarded` | **Ordinal:** `30` | **CC:** `stdcall` | **x86 stack:** `16B` | **Forwards to:** `BCRYPT.BCryptFinishHash` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptfinishhash)

The BCryptFinishHash function retrieves the hash or Message Authentication Code (MAC) value for the data accumulated from prior calls to BCryptHashData. (Forwarded directly from `ncrypt!BCryptFinishHash` to `BCRYPT.BCryptFinishHash`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptFinishHash`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptFinishHash`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptFinishHash(void* hHash, std::uint8_t* pbOutput, std::uint32_t cbOutput, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hHash` | `void*` | `inout` | `8/4B` | The handle of the hash or MAC object to use to perform the operation. This handle is obtained by calling the BCryptCreateHash or BCryptDuplicateHash functions. |
| 1 | `pbOutput` | `std::uint8_t*` | `out` | `8/4B` | A pointer to a buffer that receives the hash or MAC value. The *cbOutput* parameter contains the size of this buffer. |
| 2 | `cbOutput` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the *pbOutput* buffer. This size must exactly match the size of the hash or MAC value if it has a fixed size. |
| 3 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. This can be zero or a combination of one or more of the following values: \| Value \| Meaning \| \|-------\|---------\| \| BCRYPT_HASH_DONT_RESET_FLAG \| This flag only applies to Extendable-output functions... |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following: | Return code | Description | |-------------|-------------| | STATUS_SUCCESS | The function was successful.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptFinishHash(nullptr, nullptr, 0U, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptFreeBuffer`

**Kind:** `Forwarded` | **Ordinal:** `31` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `BCRYPT.BCryptFreeBuffer` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptfreebuffer)

The BCryptFreeBuffer function is used to free memory that was allocated by one of the CNG functions. (Forwarded directly from `ncrypt!BCryptFreeBuffer` to `BCRYPT.BCryptFreeBuffer`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptFreeBuffer`; Reads process state from `PEB` (`NtCurrentPeb()`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptFreeBuffer`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `void CBNT_WINAPI BCryptFreeBuffer(void* pvBuffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pvBuffer` | `void*` | `in` | `8/4B` | A pointer to the memory buffer to be freed. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
if (auto res = CbNt::Layers::NCrypt::InvokeBCryptFreeBuffer(nullptr); !res.has_value()) { /* handle load error */ }
```

### `ncrypt!BCryptGenRandom`

**Kind:** `Forwarded` | **Ordinal:** `32` | **CC:** `stdcall` | **x86 stack:** `16B` | **Forwards to:** `BCRYPT.BCryptGenRandom` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptgenrandom)

The BCryptGenRandom function generates a random number. (Forwarded directly from `ncrypt!BCryptGenRandom` to `BCRYPT.BCryptGenRandom`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptGenRandom`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptGenRandom`
- **Syscall Reach:** `NtReleaseSemaphore`, `NtRaiseException`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptGenRandom(void* hAlgorithm, std::uint8_t* pbBuffer, std::uint32_t cbBuffer, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hAlgorithm` | `void*` | `inout` | `8/4B` | The handle of an algorithm provider created by using the BCryptOpenAlgorithmProvider function. The algorithm that was specified when the provider was created must support the random number generator interface. |
| 1 | `pbBuffer` | `std::uint8_t*` | `inout` | `8/4B` | The address of a buffer that receives the random number. The size of this buffer is specified by the cbBuffer parameter. |
| 2 | `cbBuffer` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the pbBuffer buffer. |
| 3 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. This parameter can be zero or the following value. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_SEMAPHORE_LIMIT_EXCEEDED`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptGenRandom(nullptr, nullptr, 0U, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptGenerateKeyPair`

**Kind:** `Forwarded` | **Ordinal:** `33` | **CC:** `stdcall` | **x86 stack:** `16B` | **Forwards to:** `BCRYPT.BCryptGenerateKeyPair` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptgeneratekeypair)

The BCryptGenerateKeyPair function creates an empty public/private key pair. After you create a key by using this function, you can use the BCryptSetProperty function to set its properties; however, the key cannot be used until the BCryptFinalizeKeyPair function is called. (Forwarded directly from `ncrypt!BCryptGenerateKeyPair` to `BCRYPT.BCryptGenerateKeyPair`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptGenerateKeyPair`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptGenerateKeyPair`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptGenerateKeyPair(void* hAlgorithm, void* phKey, std::uint32_t dwLength, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hAlgorithm` | `void*` | `inout` | `8/4B` | The handle of an algorithm provider that uses asymmetric key pairs. Examples of types of algorithms include Signing, Asymmetric encryption, Key agreement, and Key encapsulation mechanism. |
| 1 | `phKey` | `void*` | `out` | `8/4B` | A pointer to a BCRYPT_KEY_HANDLE that receives the handle of the key. This handle is used in subsequent functions that require a key, such as BCryptEncrypt. |
| 2 | `dwLength` | `std::uint32_t` | `in` | `4/4B` | The length, in bits, of the key. Algorithm providers have different key size restrictions for each standard asymmetric algorithm. |
| 3 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. The allowed set of flags depends on the algorithm specified by the *hAlgorithm* parameter. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following: | Return code | Description | |--|--| | STATUS_SUCCESS | The function was successful.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_SUPPORTED`, `STATUS_NO_MEMORY`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptGenerateKeyPair(nullptr, nullptr, 0U, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptGenerateSymmetricKey`

**Kind:** `Forwarded` | **Ordinal:** `34` | **CC:** `stdcall` | **x86 stack:** `28B` | **Forwards to:** `BCRYPT.BCryptGenerateSymmetricKey` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptgeneratesymmetrickey)

The BCryptGenerateSymmetricKey function creates a key object for use with an algorithm which uses symmetric keys, using supplied secret key data. (Forwarded directly from `ncrypt!BCryptGenerateSymmetricKey` to `BCRYPT.BCryptGenerateSymmetricKey`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptGenerateSymmetricKey`; Reads process state from `PEB` (`NtCurrentPeb()`); Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `bcrypt!BCryptGenerateSymmetricKey`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptGenerateSymmetricKey(void* hAlgorithm, void* phKey, std::uint8_t* pbKeyObject, std::uint32_t cbKeyObject, std::uint8_t* pbSecret, std::uint32_t cbSecret, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hAlgorithm` | `void*` | `inout` | `8/4B` | The handle of an algorithm provider that uses symmetric keys. Examples of types of algorithms include Ciphers, and Key Derivation Functions (KDF). |
| 1 | `phKey` | `void*` | `out` | `8/4B` | A pointer to a BCRYPT_KEY_HANDLE that receives the handle of the key. This handle is used in subsequent functions that require a symmetric key, such as BCryptEncrypt and BCryptKeyDerivation. |
| 2 | `pbKeyObject` | `std::uint8_t*` | `out, opt` | `8/4B` | A pointer to a buffer that receives the key object. The *cbKeyObject* parameter contains the size of this buffer. |
| 3 | `cbKeyObject` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the *pbKeyObject* buffer. If the value of this parameter is zero and the value of the *pbKeyObject* parameter is NULL, the memory for the key object is allocated by this function, and freed by BCryptDestroyKey. |
| 4 | `pbSecret` | `std::uint8_t*` | `in` | `8/4B` | Pointer to a buffer that contains the key data from which to create the key object. |
| 5 | `cbSecret` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the *pbSecret* buffer. |
| 6 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. No flags are currently defined, so this parameter should be zero. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following: | Return code | Description | |-------------|-------------| | STATUS_SUCCESS | The function was successful.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `STATUS_NOT_SUPPORTED`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptGenerateSymmetricKey(nullptr, nullptr, nullptr, 0U, nullptr, 0U, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptGetFipsAlgorithmMode`

**Kind:** `Forwarded` | **Ordinal:** `35` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `BCRYPT.BCryptGetFipsAlgorithmMode` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptgetfipsalgorithmmode)

The BCryptGetFipsAlgorithmMode function determines whether Federal Information Processing Standard (FIPS) compliance is enabled. (Forwarded directly from `ncrypt!BCryptGetFipsAlgorithmMode` to `BCRYPT.BCryptGetFipsAlgorithmMode`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptGetFipsAlgorithmMode`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptGetFipsAlgorithmMode`
- **Syscall Reach:** `NtOpenKey`, `NtQueryValueKey`, `NtClose`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptGetFipsAlgorithmMode(std::uint8_t* pfEnabled)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pfEnabled` | `std::uint8_t*` | `out` | `8/4B` | The address of a BOOLEAN variable that receives zero if FIPS compliance is not enabled, or a nonzero value if FIPS compliance is enabled. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_DATA_ERROR`, `STATUS_INVALID_HANDLE`, `STATUS_ACCESS_DENIED`, `STATUS_TOO_LATE`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_CALLBACK_BYPASS`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptGetFipsAlgorithmMode(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptGetProperty`

**Kind:** `Forwarded` | **Ordinal:** `36` | **CC:** `stdcall` | **x86 stack:** `24B` | **Forwards to:** `BCRYPT.BCryptGetProperty` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptgetproperty)

The BCryptGetProperty function retrieves the value of a named property for a CNG object. (Forwarded directly from `ncrypt!BCryptGetProperty` to `BCRYPT.BCryptGetProperty`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptGetProperty`; Dispatches `switch (v20)` across 8 case(s) (incl. `1`, `3`, `4`, `5`, `7`, `8`); Checks flag/bitmask branch(es): `hObject & 0xF`.
- **Direct Callees:** `bcrypt!BCryptGetProperty`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptGetProperty(void* hObject, const wchar_t* pszProperty, std::uint8_t* pbOutput, std::uint32_t cbOutput, std::uint32_t* pcbResult, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hObject` | `void*` | `in` | `8/4B` | A handle that represents the CNG object to obtain the property value for. |
| 1 | `pszProperty` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that contains the name of the property to retrieve. This can be one of the predefined Cryptography Primitive Property Identifiers or a custom property identifier. |
| 2 | `pbOutput` | `std::uint8_t*` | `out` | `8/4B` | The address of a buffer that receives the property value. The *cbOutput* parameter contains the size of this buffer. |
| 3 | `cbOutput` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the *pbOutput* buffer. |
| 4 | `pcbResult` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a ULONG variable that receives the number of bytes that were copied to the *pbOutput* buffer. If the *pbOutput* parameter is NULL, this function will place the required size, in bytes, in the location pointed to by this parameter. |
| 5 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. No flags are defined for this function. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following: | Return code | Description | |--|--| | STATUS_SUCCESS | The function was successful.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_SUPPORTED`
```cpp
std::uint32_t pcbResultVal{};
const auto res = CbNt::Layers::NCrypt::InvokeBCryptGetProperty(nullptr, L"", nullptr, 0U, &pcbResultVal, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptHash`

**Kind:** `Forwarded` | **Ordinal:** `37` | **CC:** `stdcall` | **x86 stack:** `28B` | **Forwards to:** `BCRYPT.BCryptHash` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcrypthash)

Performs a single cryptographic hash or Message Authentication Code (MAC) computation. This is a convenience function that wraps calls to BCryptCreateHash, BCryptHashData, BCryptFinishHash, and BCryptDestroyHash. (Forwarded directly from `ncrypt!BCryptHash` to `BCRYPT.BCryptHash`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptHash`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptHash`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptHash(void* hAlgorithm, std::uint8_t* pbSecret, std::uint32_t cbSecret, std::uint8_t* pbInput, std::uint32_t cbInput, std::uint8_t* pbOutput, std::uint32_t cbOutput)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hAlgorithm` | `void*` | `inout` | `8/4B` | The handle of an algorithm provider that supports the hash or MAC interface. This handle is obtained by calling the BCryptOpenAlgorithmProvider function, or may be a CNG Algorithm Pseudo-handle. |
| 1 | `pbSecret` | `std::uint8_t*` | `in, opt` | `8/4B` | A pointer to a buffer that contains the key to use for a MAC. The *cbSecret* parameter contains the size of this buffer. |
| 2 | `cbSecret` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the *pbSecret* buffer. If no key is used, set this parameter to zero. |
| 3 | `pbInput` | `std::uint8_t*` | `in` | `8/4B` | A pointer to a buffer that contains the data to process. The *cbInput* parameter contains the number of bytes in this buffer. This function does not modify the contents of this buffer. |
| 4 | `cbInput` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the *pbInput* buffer. |
| 5 | `pbOutput` | `std::uint8_t*` | `out` | `8/4B` | A pointer to a buffer that receives the hash or MAC value. The cbOutput parameter contains the size of this buffer. |
| 6 | `cbOutput` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the *pbOutput* buffer. This size must exactly match the size of the hash or MAC value if it has a fixed size. |

- **Returns:** A status code indicating success or failure.
- **Possible Error / Status Codes:** `STATUS_BUFFER_TOO_SMALL`, `STATUS_NOT_SUPPORTED`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `STATUS_INVALID_HANDLE`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptHash(nullptr, nullptr, 0U, nullptr, 0U, nullptr, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptHashData`

**Kind:** `Forwarded` | **Ordinal:** `38` | **CC:** `stdcall` | **x86 stack:** `16B` | **Forwards to:** `BCRYPT.BCryptHashData` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcrypthashdata)

The BCryptHashData function appends data to an ongoing cryptographic hash or Message Authentication Code (MAC) computation. (Forwarded directly from `ncrypt!BCryptHashData` to `BCRYPT.BCryptHashData`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptHashData`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptHashData`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptHashData(void* hHash, std::uint8_t* pbInput, std::uint32_t cbInput, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hHash` | `void*` | `inout` | `8/4B` | The handle of the hash or MAC object to use to perform the operation. This handle is obtained by calling the BCryptCreateHash or BCryptDuplicateHash functions. |
| 1 | `pbInput` | `std::uint8_t*` | `in` | `8/4B` | A pointer to a buffer that contains the data to process. The *cbInput* parameter contains the number of bytes in this buffer. This function does not modify the contents of this buffer. |
| 2 | `cbInput` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the *pbInput* buffer. |
| 3 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. No flags are currently defined, so this parameter should be zero. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptHashData(nullptr, nullptr, 0U, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptImportKey`

**Kind:** `Forwarded` | **Ordinal:** `39` | **CC:** `stdcall` | **x86 stack:** `36B` | **Forwards to:** `BCRYPT.BCryptImportKey` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptimportkey)

The BCryptImportKey function imports a symmetric key from a key BLOB . The BCryptImportKeyPair function is used to import a public/private key pair . (Forwarded directly from `ncrypt!BCryptImportKey` to `BCRYPT.BCryptImportKey`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptImportKey`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptImportKey`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptImportKey(void* hAlgorithm, void* hImportKey, const wchar_t* pszBlobType, void* phKey, std::uint8_t* pbKeyObject, std::uint32_t cbKeyObject, std::uint8_t* pbInput, std::uint32_t cbInput, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hAlgorithm` | `void*` | `in` | `8/4B` | The handle of the algorithm provider to import the key. This handle is obtained by calling the BCryptOpenAlgorithmProvider function. |
| 1 | `hImportKey` | `void*` | `in, opt` | `8/4B` | The handle of the key encryption key needed to unwrap the key BLOB in the pbInput parameter. |
| 2 | `pszBlobType` | `const wchar_t*` | `in` | `8/4B` | A null-terminated Unicode string that contains an identifier that specifies the type of BLOB that is contained in the pbInput buffer. This can be one of the following values. |
| 3 | `phKey` | `void*` | `out` | `8/4B` | A pointer to a BCRYPT_KEY_HANDLE that receives the handle of the imported key. This handle is used in subsequent functions that require a key, such as BCryptEncrypt . |
| 4 | `pbKeyObject` | `std::uint8_t*` | `out, opt` | `8/4B` | A pointer to a buffer that receives the imported key object. The cbKeyObject parameter contains the size of this buffer. |
| 5 | `cbKeyObject` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the pbKeyObject buffer. |
| 6 | `pbInput` | `std::uint8_t*` | `in` | `8/4B` | The address of a buffer that contains the key BLOB to import. The cbInput parameter contains the size of this buffer. The pszBlobType parameter specifies the type of key BLOB this buffer contains. |
| 7 | `cbInput` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the pbInput buffer. |
| 8 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. No flags are currently defined, so this parameter should be zero. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_SUPPORTED`, `STATUS_BAD_KEY`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptImportKey(nullptr, nullptr, L"", nullptr, nullptr, 0U, nullptr, 0U, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptImportKeyPair`

**Kind:** `Forwarded` | **Ordinal:** `40` | **CC:** `stdcall` | **x86 stack:** `28B` | **Forwards to:** `BCRYPT.BCryptImportKeyPair` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptimportkeypair)

The BCryptImportKeyPair function imports a public/private key pair from a key BLOB. The BCryptImportKey function is used to import a symmetric key. (Forwarded directly from `ncrypt!BCryptImportKeyPair` to `BCRYPT.BCryptImportKeyPair`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptImportKeyPair`; Reads process state from `PEB` (`NtCurrentPeb()`); Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `bcrypt!BCryptImportKeyPair`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptImportKeyPair(void* hAlgorithm, void* hImportKey, const wchar_t* pszBlobType, void* phKey, std::uint8_t* pbInput, std::uint32_t cbInput, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hAlgorithm` | `void*` | `in` | `8/4B` | The handle of an algorithm provider that uses asymmetric key pairs. Examples of types of algorithms include Signing, Asymmetric encryption, Key agreement, and Key encapsulation mechanism. |
| 1 | `hImportKey` | `void*` | `inout` | `8/4B` | This parameter is not currently used and should be NULL. |
| 2 | `pszBlobType` | `const wchar_t*` | `in` | `8/4B` | A null-terminated Unicode string that contains an identifier that specifies the type of BLOB that is contained in the *pbInput* buffer. |
| 3 | `phKey` | `void*` | `out` | `8/4B` | A pointer to a BCRYPT_KEY_HANDLE that receives the handle of the imported key. This handle is used in subsequent functions that require a key, such as BCryptSignHash. |
| 4 | `pbInput` | `std::uint8_t*` | `in` | `8/4B` | The address of a buffer that contains the key BLOB to import. The *cbInput* parameter contains the size of this buffer. The *pszBlobType* parameter specifies the type of key BLOB this buffer contains. |
| 5 | `cbInput` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the *pbInput* buffer. |
| 6 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. This can be zero or the following value: \| Value \| Meaning \| \|-------\|---------\| \| BCRYPT_NO_KEY_VALIDATION \| Opt out of any applicable FIPS self-tests. \| |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following: | Return code | Description | |-------------|-------------| | STATUS_SUCCESS | The function was successful.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_BUFFER_SIZE`, `STATUS_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_SUPPORTED`, `STATUS_NO_MEMORY`, `STATUS_BAD_KEY`, `STATUS_OBJECT_TYPE_MISMATCH`, `STATUS_INVALID_CID`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptImportKeyPair(nullptr, nullptr, L"", nullptr, nullptr, 0U, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptKeyDerivation`

**Kind:** `Forwarded` | **Ordinal:** `41` | **CC:** `stdcall` | **x86 stack:** `24B` | **Forwards to:** `BCRYPT.BCryptKeyDerivation` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptkeyderivation)

The BCryptKeyDerivation function derives a key by invoking a Key Derivation Function (KDF), with all parameters explicitly being provided. It is similar in functionality to BCryptDeriveKey but directly invokes a KDF algorithm, so does not require a BCRYPT_SECRET_HANDLE value as input. (Forwarded directly from `ncrypt!BCryptKeyDerivation` to `BCRYPT.BCryptKeyDerivation`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptKeyDerivation`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptKeyDerivation`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptKeyDerivation(void* hKey, void* pParameterList, std::uint8_t* pbDerivedKey, std::uint32_t cbDerivedKey, std::uint32_t* pcbResult, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hKey` | `void*` | `in` | `8/4B` | Handle of the key derivation function (KDF) key. See Remarks. |
| 1 | `pParameterList` | `void*` | `in, opt` | `8/4B` | The address of a BCryptBufferDesc structure that contains the KDF parameters. This parameter is optional and can be NULL if it is not needed. |
| 2 | `pbDerivedKey` | `std::uint8_t*` | `out` | `8/4B` | Address of a buffer that receives the key. The *cbDerivedKey* parameter contains the size of this buffer. |
| 3 | `cbDerivedKey` | `std::uint32_t` | `in` | `4/4B` | Size, in bytes, of the buffer pointed to by the *pbDerivedKey* parameter. |
| 4 | `pcbResult` | `std::uint32_t*` | `out` | `8/4B` | Pointer to a ULONG that receives the number of bytes that were copied to the buffer pointed to by the *pbDerivedKey* parameter. |
| 5 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Flags that modify the behavior of this function. The following value can be used with the Microsoft Primitive provider. |

- **Returns:** Returns a status code that indicates the success or failure of the function.
- **Possible Error / Status Codes:** `STATUS_NOT_SUPPORTED`, `STATUS_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`
```cpp
std::uint32_t pcbResultVal{};
const auto res = CbNt::Layers::NCrypt::InvokeBCryptKeyDerivation(nullptr, nullptr, nullptr, 0U, &pcbResultVal, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptOpenAlgorithmProvider`

**Kind:** `Forwarded` | **Ordinal:** `42` | **CC:** `stdcall` | **x86 stack:** `16B` | **Forwards to:** `BCRYPT.BCryptOpenAlgorithmProvider` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptopenalgorithmprovider)

The BCryptOpenAlgorithmProvider function loads and initializes a CNG algorithm provider. Note: Callers targeting Windows 10 and later should consider using CNG Algorithm Pseudo-handles instead of opening and closing CNG algorithm providers. See remarks of the CNG Algorithm Pseudo-handle documentation for restrictions. (Forwarded directly from `ncrypt!BCryptOpenAlgorithmProvider` to `BCRYPT.BCryptOpenAlgorithmProvider`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptOpenAlgorithmProvider`; Reads process state from `PEB` (`NtCurrentPeb()`); Dynamically allocates temporary or output heap memory; Acquires synchronization primitive(s): `AcquireSRWLockShared`.
- **Direct Callees:** `bcrypt!BCryptOpenAlgorithmProvider`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptOpenAlgorithmProvider(void* phAlgorithm, const wchar_t* pszAlgId, const wchar_t* pszImplementation, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `phAlgorithm` | `void*` | `out` | `8/4B` | A pointer to a BCRYPT_ALG_HANDLE variable that receives the CNG provider handle. When you have finished using this handle, release it by passing it to the BCryptCloseAlgorithmProvider function. |
| 1 | `pszAlgId` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that identifies the requested cryptographic algorithm. This can be one of the standard CNG Algorithm Identifiers or the identifier for another registered algorithm. |
| 2 | `pszImplementation` | `const wchar_t*` | `in, opt` | `8/4B` | A pointer to a null-terminated Unicode string that identifies the specific provider to load. |
| 3 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Flags that modify the behavior of the function. This can be zero or a combination of one or more of the following values: \| Value \| Meaning \| \|-------\|---------\| \| BCRYPT_ALG_HANDLE_HMAC_FLAG \| The provider will perform the Hash-Based Message Authentication... |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following: | Return code | Description | |-------------|-------------| | STATUS_SUCCESS | The function was successful.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_NOT_FOUND`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `STATUS_NOT_SUPPORTED`, `S_OK`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_INVALID_HANDLE`, `STATUS_HMAC_NOT_SUPPORTED`, `STATUS_INTERNAL_ERROR`, `STATUS_INVALID_CID`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptOpenAlgorithmProvider(nullptr, L"", L"", 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptProcessMultiOperations`

**Kind:** `Forwarded` | **Ordinal:** `43` | **CC:** `stdcall` | **x86 stack:** `20B` | **Forwards to:** `BCRYPT.BCryptProcessMultiOperations` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptprocessmultioperations)

The BCryptProcessMultiOperations function processes a sequence of operations on a multi-object state. (Forwarded directly from `ncrypt!BCryptProcessMultiOperations` to `BCRYPT.BCryptProcessMultiOperations`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptProcessMultiOperations`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptProcessMultiOperations`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptProcessMultiOperations(void* hObject, std::uint32_t operationType, void* pOperations, std::uint32_t cbOperations, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hObject` | `void*` | `in` | `8/4B` | BCRYPT_HANDLE* [in, out] A handle to a multi-object state, such as one created by the BCryptCreateMultiHash function. |
| 1 | `operationType` | `std::uint32_t` | `in` | `4/4B` | BCRYPT_MULTI_OPERATION_TYPE* [in] One of the BCRYPT_OPERATION_TYPE_\* values. Currently the only defined value is BCRYPT_OPERATION_TYPE_HASH. |
| 2 | `pOperations` | `void*` | `in` | `8/4B` | PVOID* [in] A pointer to an array of operation command structures. For hashing, it is a pointer to an array of BCRYPT_MULTI_HASH_OPERATION structures. |
| 3 | `cbOperations` | `std::uint32_t` | `in` | `4/4B` | ULONG* [in] The size, in bytes, of the *pOperations* array. |
| 4 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | ULONG* [in] Specify a value of zero (0). |

- **Returns:** Returns a status code that indicates the success or failure of the function. If the method succeeds, it will return STATUS_SUCCESS. For other NTSTATUS values, see NTSTATUS Values.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptProcessMultiOperations(nullptr, 0U, nullptr, 0U, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptQueryContextConfiguration`

**Kind:** `Forwarded` | **Ordinal:** `44` | **CC:** `stdcall` | **x86 stack:** `16B` | **Forwards to:** `BCRYPT.BCryptQueryContextConfiguration` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptquerycontextconfiguration)

[ BCryptQueryContextConfiguration is available for use in the operating systems specified in the Requirements section. It may be altered or unavailable in subsequent versions.] The BCryptQueryContextConfiguration function retrieves the current configuration for the specified CNG context. (Forwarded directly from `ncrypt!BCryptQueryContextConfiguration` to `BCRYPT.BCryptQueryContextConfiguration`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptQueryContextConfiguration`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptQueryContextConfiguration`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptQueryContextConfiguration(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t* pcbBuffer, void* ppBuffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwTable` | `std::uint32_t` | `in` | `4/4B` | Identifies the configuration table that the context exists in. This can be one of the following values. |
| 1 | `pszContext` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that contains the identifier of the context to obtain the configuration information for. |
| 2 | `pcbBuffer` | `std::uint32_t*` | `inout` | `8/4B` | The address of a ULONG variable that, on entry, contains the size, in bytes, of the buffer pointed to by ppBuffer . |
| 3 | `ppBuffer` | `void*` | `inout` | `8/4B` | The address of a pointer to a CRYPT_CONTEXT_CONFIG structure that receives the context configuration information retrieved by this function. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `STATUS_NOT_FOUND`, `STATUS_PRIMARY_TRANSPORT_CONNECT_FAILED`, `STATUS_WAIT_1`
```cpp
std::uint32_t pcbBufferVal{};
const auto res = CbNt::Layers::NCrypt::InvokeBCryptQueryContextConfiguration(0U, L"", &pcbBufferVal, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptQueryContextFunctionConfiguration`

**Kind:** `Forwarded` | **Ordinal:** `45` | **CC:** `stdcall` | **x86 stack:** `24B` | **Forwards to:** `BCRYPT.BCryptQueryContextFunctionConfiguration` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptquerycontextfunctionconfiguration)

[ BCryptQueryContextFunctionConfiguration is available for use in the operating systems specified in the Requirements section. It may be altered or unavailable in subsequent versions.] The BCryptQueryContextFunctionConfiguration function obtains the cryptographic function configuration information for an existing CNG context. (Forwarded directly from `ncrypt!BCryptQueryContextFunctionConfiguration` to `BCRYPT.BCryptQueryContextFunctionConfiguration`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptQueryContextFunctionConfiguration`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptQueryContextFunctionConfiguration`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptQueryContextFunctionConfiguration(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t dwInterface, const wchar_t* pszFunction, std::uint32_t* pcbBuffer, void* ppBuffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwTable` | `std::uint32_t` | `in` | `4/4B` | Identifies the configuration table that the context exists in. This can be one of the following values. |
| 1 | `pszContext` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that contains the identifier of the context to obtain the function configuration information for. |
| 2 | `dwInterface` | `std::uint32_t` | `in` | `4/4B` | Identifies the cryptographic interface to obtain the function configuration information for. This can be one of the following values. |
| 3 | `pszFunction` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that contains the identifier of the cryptographic function to obtain the configuration information for. |
| 4 | `pcbBuffer` | `std::uint32_t*` | `inout` | `8/4B` | The address of a ULONG variable that, on entry, contains the size, in bytes, of the buffer pointed to by ppBuffer . |
| 5 | `ppBuffer` | `void*` | `inout` | `8/4B` | The address of a pointer to a CRYPT_CONTEXT_FUNCTION_CONFIG structure that receives the function configuration information retrieved by this function. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `STATUS_NOT_FOUND`, `STATUS_PRIMARY_TRANSPORT_CONNECT_FAILED`, `STATUS_WAIT_1`
```cpp
std::uint32_t pcbBufferVal{};
const auto res = CbNt::Layers::NCrypt::InvokeBCryptQueryContextFunctionConfiguration(0U, L"", 0U, L"", &pcbBufferVal, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptQueryContextFunctionProperty`

**Kind:** `Forwarded` | **Ordinal:** `46` | **CC:** `stdcall` | **x86 stack:** `28B` | **Forwards to:** `BCRYPT.BCryptQueryContextFunctionProperty` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptquerycontextfunctionproperty)

The BCryptQueryContextFunctionProperty function obtains the value of a named property for a cryptographic function in an existing CNG context. (Forwarded directly from `ncrypt!BCryptQueryContextFunctionProperty` to `BCRYPT.BCryptQueryContextFunctionProperty`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptQueryContextFunctionProperty`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptQueryContextFunctionProperty`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptQueryContextFunctionProperty(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t dwInterface, const wchar_t* pszFunction, const wchar_t* pszProperty, std::uint32_t* pcbValue, void* ppbValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwTable` | `std::uint32_t` | `in` | `4/4B` | Identifies the configuration table that the context exists in. This can be one of the following values. |
| 1 | `pszContext` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that contains the identifier of the context to obtain the function property from. |
| 2 | `dwInterface` | `std::uint32_t` | `in` | `4/4B` | Identifies the cryptographic interface that the function exists in. This can be one of the following values. |
| 3 | `pszFunction` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that contains the identifier of the cryptographic function to obtain the property for. |
| 4 | `pszProperty` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that contains the identifier of the property to obtain. |
| 5 | `pcbValue` | `std::uint32_t*` | `inout` | `8/4B` | The address of a ULONG variable that, on entry, contains the size, in bytes, of the buffer pointed to by ppbValue . |
| 6 | `ppbValue` | `void*` | `inout` | `8/4B` | The address of a pointer to a buffer that receives the property data. The size and format of this buffer depends on the format of the property being retrieved. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `STATUS_NOT_FOUND`
```cpp
std::uint32_t pcbValueVal{};
const auto res = CbNt::Layers::NCrypt::InvokeBCryptQueryContextFunctionProperty(0U, L"", 0U, L"", L"", &pcbValueVal, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptQueryProviderRegistration`

**Kind:** `Forwarded` | **Ordinal:** `47` | **CC:** `stdcall` | **x86 stack:** `20B` | **Forwards to:** `BCRYPT.BCryptQueryProviderRegistration` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptqueryproviderregistration)

The BCryptQueryProviderRegistration function retrieves information about a CNG provider. (Forwarded directly from `ncrypt!BCryptQueryProviderRegistration` to `BCRYPT.BCryptQueryProviderRegistration`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptQueryProviderRegistration`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptQueryProviderRegistration`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptQueryProviderRegistration(const wchar_t* pszProvider, std::uint32_t dwMode, std::uint32_t dwInterface, std::uint32_t* pcbBuffer, void* ppBuffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszProvider` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that contains the name of the provider to obtain information about. |
| 1 | `dwMode` | `std::uint32_t` | `in` | `4/4B` | Specifies the type of information to retrieve. This can be one of the following values. |
| 2 | `dwInterface` | `std::uint32_t` | `in` | `4/4B` | Specifies the interface to retrieve information for. This can be one of the following values. |
| 3 | `pcbBuffer` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a ULONG value that, on entry, contains the size, in bytes, of the buffer pointed to by the ppBuffer parameter. |
| 4 | `ppBuffer` | `void*` | `inout` | `8/4B` | A pointer to a buffer pointer that receives a CRYPT_PROVIDER_REG structure and other data that describes the provider. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_NOT_FOUND`
```cpp
std::uint32_t pcbBufferVal{};
const auto res = CbNt::Layers::NCrypt::InvokeBCryptQueryProviderRegistration(L"", 0U, 0U, &pcbBufferVal, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptRegisterConfigChangeNotify`

**Kind:** `Forwarded` | **Ordinal:** `48` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `BCRYPT.BCryptRegisterConfigChangeNotify` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptregisterconfigchangenotify)

[ BCryptRegisterConfigChangeNotify is deprecated beginning with Windows 10.] The BCryptRegisterConfigChangeNotify(HANDLE*) function creates a user mode CNG configuration change event handler. (Forwarded directly from `ncrypt!BCryptRegisterConfigChangeNotify` to `BCRYPT.BCryptRegisterConfigChangeNotify`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptRegisterConfigChangeNotify`; Emits ETW / TraceLogging telemetry event(s).
- **Direct Callees:** `bcrypt!BCryptRegisterConfigChangeNotify`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptRegisterConfigChangeNotify(void* pEvent)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pEvent` | `void*` | `out` | `8/4B` | The address of a HANDLE variable that receives the event handle. Use one of the Wait Functions , such as WaitForSingleObject , to determine when the event has been signaled. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_BAD_LENGTH`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_PARAMETER`, `ERROR_ACCESS_DENIED`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_NOT_SUPPORTED`, `ERROR_OBJECT_NAME_EXISTS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_INVALID_PARAMETER_2`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptRegisterConfigChangeNotify(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptRegisterProvider`

**Kind:** `Forwarded` | **Ordinal:** `49` | **CC:** `stdcall` | **x86 stack:** `12B` | **Forwards to:** `BCRYPT.BCryptRegisterProvider`

Registers provider within the CNG cryptographic; delegates to `bcrypt!BcpIsValidString`, `bcrypt!BcpIsValidProviderReg`, `bcrypt!IoPack_Registration_ParamBlock`, `bcrypt!SafeAllocaAllocateFromHeap`. (Forwarded directly from `ncrypt!BCryptRegisterProvider` to `BCRYPT.BCryptRegisterProvider`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptRegisterProvider`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptRegisterProvider`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptRegisterProvider(const std::uint16_t* inputWords, std::int32_t value, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputWords` | `const std::uint16_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying input words. |
| 1 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `STATUS_REPARSE_GLOBAL`, `STATUS_ABANDONED`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptRegisterProvider(nullptr, 0, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptRemoveContextFunction`

**Kind:** `Forwarded` | **Ordinal:** `50` | **CC:** `stdcall` | **x86 stack:** `16B` | **Forwards to:** `BCRYPT.BCryptRemoveContextFunction` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptremovecontextfunction)

[ BCryptRemoveContextFunction is available for use in the operating systems specified in the Requirements section. It may be altered or unavailable in subsequent versions.] The BCryptRemoveContextFunction function removes a cryptographic function from the list of functions that are supported by an existing CNG context. (Forwarded directly from `ncrypt!BCryptRemoveContextFunction` to `BCRYPT.BCryptRemoveContextFunction`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptRemoveContextFunction`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptRemoveContextFunction`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptRemoveContextFunction(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t dwInterface, const wchar_t* pszFunction)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwTable` | `std::uint32_t` | `in` | `4/4B` | Identifies the configuration table that the context exists in. This can be one of the following values. |
| 1 | `pszContext` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that contains the identifier of the context to remove the function from. |
| 2 | `dwInterface` | `std::uint32_t` | `in` | `4/4B` | Identifies the cryptographic interface to remove the function from. This can be one of the following values. |
| 3 | `pszFunction` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that contains the identifier of the cryptographic function to remove. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_FOUND`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptRemoveContextFunction(0U, L"", 0U, L"");
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptRemoveContextFunctionProvider`

**Kind:** `Forwarded` | **Ordinal:** `51` | **CC:** `stdcall` | **x86 stack:** `20B` | **Forwards to:** `BCRYPT.BCryptRemoveContextFunctionProvider`

Removes context function provider within the CNG cryptographic; delegates to `bcrypt!ValidateTableId`, `bcrypt!ValidateInterfaceId`, `bcrypt!IoPack_Configuration_ParamBlock`, `bcrypt!SafeAllocaAllocateFromHeap`. (Forwarded directly from `ncrypt!BCryptRemoveContextFunctionProvider` to `BCRYPT.BCryptRemoveContextFunctionProvider`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptRemoveContextFunctionProvider`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptRemoveContextFunctionProvider`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptRemoveContextFunctionProvider(std::int32_t value, const std::uint16_t* inputWords, std::int32_t value2, std::uint16_t* outputWords, std::uint16_t* outputWords2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 1 | `inputWords` | `const std::uint16_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying input words. |
| 2 | `value2` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value2. |
| 3 | `outputWords` | `std::uint16_t*` | `out` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for output words. |
| 4 | `outputWords2` | `std::uint16_t*` | `out` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for output words2. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptRemoveContextFunctionProvider(0, nullptr, 0, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptResolveProviders`

**Kind:** `Forwarded` | **Ordinal:** `52` | **CC:** `stdcall` | **x86 stack:** `32B` | **Forwards to:** `BCRYPT.BCryptResolveProviders` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptresolveproviders)

The BCryptResolveProviders function obtains a collection of all of the providers that meet the specified criteria. (Forwarded directly from `ncrypt!BCryptResolveProviders` to `BCRYPT.BCryptResolveProviders`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptResolveProviders`; Reads process state from `PEB` (`NtCurrentPeb()`); Checks flag/bitmask branch(es): `dwFlags & 0xFFFFFFFC`; Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `bcrypt!BCryptResolveProviders`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptResolveProviders(const wchar_t* pszContext, std::uint32_t dwInterface, const wchar_t* pszFunction, const wchar_t* pszProvider, std::uint32_t dwMode, std::uint32_t dwFlags, std::uint32_t* pcbBuffer, void* ppBuffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pszContext` | `const wchar_t*` | `in, opt` | `8/4B` | A pointer to a null-terminated Unicode string that contains the identifier of the context for which to obtain the providers. If this is set to NULL or to an empty string, the default context is assumed. |
| 1 | `dwInterface` | `std::uint32_t` | `in, opt` | `4/4B` | The identifier of an interface that the provider must support. This must be one of the CNG Interface Identifiers . If the pszFunction parameter is not NULL or an empty string, you can set dwInterface to zero to force the function to infer the interface. |
| 2 | `pszFunction` | `const wchar_t*` | `in, opt` | `8/4B` | A pointer to a null-terminated Unicode string that contains the algorithm or function identifier that the provider must support. |
| 3 | `pszProvider` | `const wchar_t*` | `in, opt` | `8/4B` | A pointer to a null-terminated Unicode string that contains the name of the provider to retrieve. |
| 4 | `dwMode` | `std::uint32_t` | `in` | `4/4B` | Specifies the type of provider to retrieve. This can be one of the following values. |
| 5 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. This can be a zero or a combination of one or more of the following values. |
| 6 | `pcbBuffer` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a DWORD value that, on entry, contains the size, in bytes, of the buffer pointed to by the ppBuffer parameter. On exit, this value receives either the number of bytes copied to the buffer or the required size, in bytes, of the buffer. |
| 7 | `ppBuffer` | `void*` | `inout` | `8/4B` | The address of a CRYPT_PROVIDER_REFS pointer that receives the collection of providers that meet the specified criteria. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_FOUND`, `STATUS_REPARSE_GLOBAL`, `STATUS_ABANDONED`, `STATUS_NO_MEMORY`, `STATUS_INTERNAL_ERROR`, `STATUS_BUFFER_OVERFLOW`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`
```cpp
std::uint32_t pcbBufferVal{};
const auto res = CbNt::Layers::NCrypt::InvokeBCryptResolveProviders(L"", 0U, L"", L"", 0U, 0U, &pcbBufferVal, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptSecretAgreement`

**Kind:** `Forwarded` | **Ordinal:** `53` | **CC:** `stdcall` | **x86 stack:** `16B` | **Forwards to:** `BCRYPT.BCryptSecretAgreement` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptsecretagreement)

The BCryptSecretAgreement function creates a secret agreement value from a private and a public key. (Forwarded directly from `ncrypt!BCryptSecretAgreement` to `BCRYPT.BCryptSecretAgreement`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptSecretAgreement`; Reads process state from `PEB` (`NtCurrentPeb()`); Dynamically allocates temporary or output heap memory.
- **Direct Callees:** `bcrypt!BCryptSecretAgreement`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptSecretAgreement(void* hPrivKey, void* hPubKey, void* phAgreedSecret, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hPrivKey` | `void*` | `in` | `8/4B` | The handle of the private key to use to create the secret agreement value. This key and the hPubKey key must come from the same CNG cryptographic algorithm provider. |
| 1 | `hPubKey` | `void*` | `in` | `8/4B` | The handle of the public key to use to create the secret agreement value. This key and the hPrivKey key must come from the same CNG cryptographic algorithm provider. |
| 2 | `phAgreedSecret` | `void*` | `out` | `8/4B` | A pointer to a BCRYPT_SECRET_HANDLE that receives a handle that represents the secret agreement value. This handle must be released by passing it to the BCryptDestroySecret function when it is no longer needed. |
| 3 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. No flags are defined for this function. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_SUPPORTED`, `STATUS_NO_MEMORY`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptSecretAgreement(nullptr, nullptr, nullptr, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptSetAuditingInterface`

**Kind:** `Forwarded` | **Ordinal:** `54` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `BCRYPT.BCryptSetAuditingInterface`

Updates or configures auditing interface within the CNG cryptographic; delegates to `kernel32!GetCurrentProcess`, `kernelbase!OpenProcessToken`, `kernelbase!GetLastError`, `kernelbase!PrivilegeCheck`; reaches syscall(s) `NtOpenProcessToken`, `NtPrivilegeCheck`, `NtAllocateVirtualMemory`. (Forwarded directly from `ncrypt!BCryptSetAuditingInterface` to `BCRYPT.BCryptSetAuditingInterface`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptSetAuditingInterface`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptSetAuditingInterface`
- **Syscall Reach:** `NtOpenProcessToken`, `NtPrivilegeCheck`, `NtAllocateVirtualMemory`, `NtClose`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetEvent`, `NtTraceControl`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptSetAuditingInterface(const void* auditingInterface)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `auditingInterface` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying auditing interface input data. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_INVALID_HANDLE`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_NOT_ENOUGH_QUOTA`, `ERROR_GEN_FAILURE`, `ERROR_BAD_IMPERSONATION_LEVEL`, `ERROR_NOACCESS`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_INVALID_HANDLE`, `STATUS_OBJECT_TYPE_MISMATCH`, `STATUS_QUOTA_EXCEEDED`, `STATUS_UNSUCCESSFUL`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptSetAuditingInterface(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptSetContextFunctionProperty`

**Kind:** `Forwarded` | **Ordinal:** `55` | **CC:** `stdcall` | **x86 stack:** `28B` | **Forwards to:** `BCRYPT.BCryptSetContextFunctionProperty` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptsetcontextfunctionproperty)

The BCryptSetContextFunctionProperty function sets the value of a named property for a cryptographic function in an existing CNG context. (Forwarded directly from `ncrypt!BCryptSetContextFunctionProperty` to `BCRYPT.BCryptSetContextFunctionProperty`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptSetContextFunctionProperty`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptSetContextFunctionProperty`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptSetContextFunctionProperty(std::uint32_t dwTable, const wchar_t* pszContext, std::uint32_t dwInterface, const wchar_t* pszFunction, const wchar_t* pszProperty, std::uint32_t cbValue, std::uint8_t* pbValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwTable` | `std::uint32_t` | `in` | `4/4B` | Identifies the configuration table that the context exists in. This can be one of the following values. |
| 1 | `pszContext` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that contains the identifier of the context to set the function property in. |
| 2 | `dwInterface` | `std::uint32_t` | `in` | `4/4B` | Identifies the cryptographic interface that the function exists in. This can be one of the following values. |
| 3 | `pszFunction` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that contains the identifier of the cryptographic function to set the property for. |
| 4 | `pszProperty` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that contains the identifier of the property to set. |
| 5 | `cbValue` | `std::uint32_t` | `in` | `4/4B` | Contains the size, in bytes, of the pbValue buffer. This is the exact number of bytes that will be stored. If the property value is a string, you should add the size of one character to also store the terminating null character, if needed. |
| 6 | `pbValue` | `std::uint8_t*` | `in` | `8/4B` | The address of a buffer that contains the new property value. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `STATUS_NOT_FOUND`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptSetContextFunctionProperty(0U, L"", 0U, L"", L"", 0U, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptSetProperty`

**Kind:** `Forwarded` | **Ordinal:** `56` | **CC:** `stdcall` | **x86 stack:** `20B` | **Forwards to:** `BCRYPT.BCryptSetProperty` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptsetproperty)

The BCryptSetProperty function sets the value of a named property for a CNG object. (Forwarded directly from `ncrypt!BCryptSetProperty` to `BCRYPT.BCryptSetProperty`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptSetProperty`; Checks flag/bitmask branch(es): `hObject & 0xF`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptSetProperty`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptSetProperty(void* hObject, const wchar_t* pszProperty, std::uint8_t* pbInput, std::uint32_t cbInput, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hObject` | `void*` | `inout` | `8/4B` | A handle that represents the CNG object to set the property value for. |
| 1 | `pszProperty` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that contains the name of the property to set. This can be one of the predefined Cryptography Primitive Property Identifiers or a custom property identifier. |
| 2 | `pbInput` | `std::uint8_t*` | `in` | `8/4B` | The address of a buffer that contains the new property value. The *cbInput* parameter contains the size of this buffer. |
| 3 | `cbInput` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the *pbInput* buffer. |
| 4 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. No flags are defined for this function. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following: | Return code | Description | |--|--| | STATUS_SUCCESS | The function was successful.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_SUPPORTED`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptSetProperty(nullptr, L"", nullptr, 0U, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptSignHash`

**Kind:** `Forwarded` | **Ordinal:** `57` | **CC:** `stdcall` | **x86 stack:** `32B` | **Forwards to:** `BCRYPT.BCryptSignHash` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptsignhash)

The BCryptSignHash function creates a signature over data to be signed. (Forwarded directly from `ncrypt!BCryptSignHash` to `BCRYPT.BCryptSignHash`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptSignHash`; Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptSignHash`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptSignHash(void* hKey, void* pPaddingInfo, std::uint8_t* pbInput, std::uint32_t cbInput, std::uint8_t* pbOutput, std::uint32_t cbOutput, std::uint32_t* pcbResult, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hKey` | `void*` | `in` | `8/4B` | The handle of the private key to use to generate the signature. |
| 1 | `pPaddingInfo` | `void*` | `in, opt` | `8/4B` | A pointer to a structure that contains padding information. The actual type of structure this parameter points to depends on the value of the *dwFlags* parameter. When *dwFlags* is 0, this parameter must be NULL. |
| 2 | `pbInput` | `std::uint8_t*` | `in, opt` | `8/4B` | A pointer to a buffer that contains the input to be signed. The *cbInput* parameter contains the size of this buffer. |
| 3 | `cbInput` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the *pbInput* buffer. |
| 4 | `pbOutput` | `std::uint8_t*` | `out, opt` | `8/4B` | The address of a buffer to receive the signature produced by this function. The *cbOutput* parameter contains the size of this buffer. |
| 5 | `cbOutput` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the *pbOutput* buffer. This parameter is ignored if the *pbOutput* parameter is NULL. |
| 6 | `pcbResult` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a ULONG variable that receives the number of bytes copied to the *pbOutput* buffer. If *pbOutput* is NULL, this receives the size, in bytes, required for the signature. |
| 7 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. The allowed set of flags depends on the type of key specified by the *hKey* parameter. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following: | Return code | Description | |-------------|-------------| | STATUS_SUCCESS | The function was successful.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_INVALID_HANDLE`, `STATUS_NO_MEMORY`, `STATUS_NOT_SUPPORTED`, `STATUS_BUFFER_TOO_SMALL`
```cpp
std::uint32_t pcbResultVal{};
const auto res = CbNt::Layers::NCrypt::InvokeBCryptSignHash(nullptr, nullptr, nullptr, 0U, nullptr, 0U, &pcbResultVal, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptUnregisterConfigChangeNotify`

**Kind:** `Forwarded` | **Ordinal:** `58` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `BCRYPT.BCryptUnregisterConfigChangeNotify` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptunregisterconfigchangenotify)

The BCryptUnregisterConfigChangeNotify(HANDLE) function removes a user mode CNG configuration change event handler that was created by using the BCryptRegisterConfigChangeNotify(HANDLE*) function. (Forwarded directly from `ncrypt!BCryptUnregisterConfigChangeNotify` to `BCRYPT.BCryptUnregisterConfigChangeNotify`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptUnregisterConfigChangeNotify`; Emits ETW / TraceLogging telemetry event(s).
- **Direct Callees:** `bcrypt!BCryptUnregisterConfigChangeNotify`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptUnregisterConfigChangeNotify(void* pEvent)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pEvent` | `void*` | `in` | `8/4B` | The handle of the event to remove. This is the handle that was obtained by using the BCryptRegisterConfigChangeNotify(HANDLE*) function. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_BAD_LENGTH`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_PARAMETER`, `ERROR_ACCESS_DENIED`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_NOT_SUPPORTED`, `ERROR_OBJECT_NAME_EXISTS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_INVALID_PARAMETER_2`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptUnregisterConfigChangeNotify(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptUnregisterProvider`

**Kind:** `Forwarded` | **Ordinal:** `59` | **CC:** `stdcall` | **x86 stack:** `4B` | **Forwards to:** `BCRYPT.BCryptUnregisterProvider`

Unregisters provider within the CNG cryptographic; delegates to `bcrypt!IoPack_Registration_ParamBlock`, `bcrypt!SafeAllocaAllocateFromHeap`, `bcrypt!IoCallKernelDriver`, `bcrypt!WinErrorToNtStatus`. (Forwarded directly from `ncrypt!BCryptUnregisterProvider` to `BCRYPT.BCryptUnregisterProvider`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptUnregisterProvider`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptUnregisterProvider`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptUnregisterProvider(const std::uint16_t* inputWords)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputWords` | `const std::uint16_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying input words. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptUnregisterProvider(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!BCryptVerifySignature`

**Kind:** `Forwarded` | **Ordinal:** `60` | **CC:** `stdcall` | **x86 stack:** `28B` | **Forwards to:** `BCRYPT.BCryptVerifySignature` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptverifysignature)

The BCryptVerifySignature function verifies that the specified signature matches the specified data. (Forwarded directly from `ncrypt!BCryptVerifySignature` to `BCRYPT.BCryptVerifySignature`.)

- **Internal Behavior / Modes:** PE export forwarder resolving to `bcrypt!BCryptVerifySignature`; Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptVerifySignature`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptVerifySignature(void* hKey, void* pPaddingInfo, std::uint8_t* pbHash, std::uint32_t cbHash, std::uint8_t* pbSignature, std::uint32_t cbSignature, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hKey` | `void*` | `in` | `8/4B` | The handle of the key to use to verify the signature. This must contain the public key portion of the key pair used to sign the data with the BCryptSignHash function. |
| 1 | `pPaddingInfo` | `void*` | `in, opt` | `8/4B` | A pointer to a structure that contains padding information. The actual type of structure this parameter points to depends on the value of the *dwFlags* parameter. When *dwFlags* is 0, this parameter must be NULL. |
| 2 | `pbHash` | `std::uint8_t*` | `in, opt` | `8/4B` | The address of a buffer that contains the input to be verified. The *cbHash* parameter contains the size of this buffer. |
| 3 | `cbHash` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the *pbHash* buffer. |
| 4 | `pbSignature` | `std::uint8_t*` | `in` | `8/4B` | The address of a buffer that contains the signature of the data. The BCryptSignHash function is used to create the signature. The *cbSignature* parameter contains the size of this buffer. |
| 5 | `cbSignature` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the *pbSignature* buffer. The BCryptSignHash function is used to create the signature. |
| 6 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. The allowed set of flags depends on the type of key specified by the *hKey* parameter. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following: | Return code | Description | |-------------|-------------| | STATUS_SUCCESS | The function was successful.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_SIGNATURE`, `STATUS_INVALID_PARAMETER`, `STATUS_INVALID_HANDLE`, `STATUS_NO_MEMORY`, `STATUS_NOT_SUPPORTED`, `STATUS_INTERNAL_ERROR`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeBCryptVerifySignature(nullptr, nullptr, nullptr, 0U, nullptr, 0U, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!GetIsolationServerInterface`

**Kind:** `Function` | **Ordinal:** `61` | **RVA:** `0x1A910` | **CC:** `stdcall` | **x86 stack:** `12B`

Retrieves isolation server interface within the CNG key storage; operates directly in `ncrypt.dll` with `3` parameter(s).

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Signature:** `std::int32_t CBNT_WINAPI GetIsolationServerInterface(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused1. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused2. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused3. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `ERROR_PROC_NOT_FOUND`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeGetIsolationServerInterface(0ULL, 0ULL, 0ULL);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!GetKeyStorageInterface`

**Kind:** `Function` | **Ordinal:** `62` | **RVA:** `0x1A910` | **CC:** `stdcall` | **x86 stack:** `12B`

Retrieves key storage interface within the CNG key storage; operates directly in `ncrypt.dll` with `3` parameter(s).

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Signature:** `std::int32_t CBNT_WINAPI GetKeyStorageInterface(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused1. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused2. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused3. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `ERROR_PROC_NOT_FOUND`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeGetKeyStorageInterface(0ULL, 0ULL, 0ULL);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!GetSChannelInterface`

**Kind:** `Function` | **Ordinal:** `63` | **RVA:** `0x1A910` | **CC:** `stdcall` | **x86 stack:** `12B`

Retrieves s channel interface within the CNG key storage; operates directly in `ncrypt.dll` with `3` parameter(s).

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Signature:** `std::int32_t CBNT_WINAPI GetSChannelInterface(std::uintptr_t unused1, std::uintptr_t unused2, std::uintptr_t unused3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused1. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused2. |
| 2 | `unused3` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused3. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `ERROR_PROC_NOT_FOUND`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeGetSChannelInterface(0ULL, 0ULL, 0ULL);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptCloseKeyProtector`

**Kind:** `Function` | **Ordinal:** `64` | **RVA:** `0xA180` | **CC:** `stdcall` | **x86 stack:** `4B`

Closes key protector within the CNG key storage; delegates to `ncrypt!UnloadProvider`, `ncrypt!MSCryptFree`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ncrypt!UnloadProvider`, `ncrypt!MSCryptFree`, `ncrypt!WPP_SF_sDsd`, `ncrypt!WPP_SF_q`, `ncrypt!WPP_SF_qD`
- **Callers (2 across corpus):** `ncrypt!CNG_FreeProtectionDescriptor`, `ncrypt!NCryptOpenKeyProtector`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptCloseKeyProtector(void* keyProtector)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `keyProtector` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing key protector storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeNCryptCloseKeyProtector(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptCloseProtectionDescriptor`

**Kind:** `Function` | **Ordinal:** `65` | **RVA:** `0xB110` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncryptprotect/nf-ncryptprotect-ncryptcloseprotectiondescriptor)

The NCryptCloseProtectionDescriptor function zeros and frees a protection descriptor object and releases its handle.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ncrypt!CNG_FreeProtectionDescriptor`, `ncrypt!NCryptMsgClose`, `ncrypt!MSCryptFree`, `ncrypt!WPP_SF_sDsd`
- **Callers (41 across corpus):** `certpkicmdlet!sub_1800081A8`, `cryptowinrt!Windows::Security::Cryptography::Core::CDataProtecti`, `cryptuiwizard!sub_18001138C`, `efscore!EfsxStreamDpapiNgProtectorDataCreate`, `efscore!EfsxStreamExtractDpapiNgFileKey`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptCloseProtectionDescriptor(void* hDescriptor)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hDescriptor` | `void*` | `in` | `8/4B` | Handle of a protection descriptor created by calling NCryptCreateProtectionDescriptor . |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `NTE_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeNCryptCloseProtectionDescriptor(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptCreateClaim`

**Kind:** `Function` | **Ordinal:** `66` | **RVA:** `0x13100` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncrypt/nf-ncrypt-ncryptcreateclaim)

Creates a key attestation claim. In `ncrypt.dll`, it accepts 8 parameter(s) (`hSubjectKey`, `hAuthorityKey`, `dwClaimType`, `pParameterList` (+4 more)); delegates to `ncrypt!ValidateClientKeyHandle`, `ncrypt!Feature_Key_Guard_Attestation__private_ReportUsageFallba`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `Feature_Key_Guard_Attestation__private_featureState & 0x10`; Consults Windows feature-staging gate (`Feature_*` / WIL).
- **Direct Callees:** `ncrypt!ValidateClientKeyHandle`, `ncrypt!Feature_Key_Guard_Attestation__private_ReportUsageFallba`, `ncrypt!WPP_SF_PDD`, `ncrypt!NormalizeNteStatus`, `ncrypt!DebugTraceError`, `ncrypt!EtwLogNCryptOperationFailed`
- **Callers (19 across corpus):** `aadcloudap!TokenBindingHelper::GenerateHardwareBindingClaim`, `aadcloudap!TokenBindingHelper::GenerateKeyGuardBindingClaim`, `aadcloudap!TokenBindingHelper::IsKeyGuardWithAttestationAvailab`, `certenroll!CertEnroll::myNCCreateClaim`, `cryptngc!NgcUtils::GetAttestationStatement`, `crypttpmeksvc!EKCliTpmEndorsementKeyCreateAikClaim`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptCreateClaim(std::uintptr_t hSubjectKey, std::uintptr_t hAuthorityKey, std::uint32_t dwClaimType, void* pParameterList, std::uint8_t* pbClaimBlob, std::uint32_t cbClaimBlob, std::uint32_t* pcbResult, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hSubjectKey` | `std::uintptr_t` | `in` | `8/4B` | The subject key handle that the claim is created for. |
| 1 | `hAuthorityKey` | `std::uintptr_t` | `in, opt` | `8/4B` | The authority key handle that the claim is based on. |
| 2 | `dwClaimType` | `std::uint32_t` | `in` | `4/4B` | The type of claim. |
| 3 | `pParameterList` | `void*` | `in, opt` | `8/4B` | An optional parameter list. |
| 4 | `pbClaimBlob` | `std::uint8_t*` | `out` | `8/4B` | Output of the created claim blob. |
| 5 | `cbClaimBlob` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the *pbClaimBlob* buffer. |
| 6 | `pcbResult` | `std::uint32_t*` | `out` | `8/4B` | The output of the created claim blob. |
| 7 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | There are currently no flags defined. The *dwFlags* parameter should be set to 0. |

- **Returns:** Returns a status code that indicates the success or failure of the function.
- **Possible Error / Status Codes:** `NTE_NOT_SUPPORTED`, `STATUS_LONGJUMP`
```cpp
std::uint32_t pcbResultVal{};
const auto res = CbNt::Layers::NCrypt::InvokeNCryptCreateClaim(0ULL, 0ULL, 0U, nullptr, nullptr, 0U, &pcbResultVal, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptCreatePersistedKey`

**Kind:** `Function` | **Ordinal:** `67` | **RVA:** `0x85B0` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncrypt/nf-ncrypt-ncryptcreatepersistedkey)

The NCryptCreatePersistedKey function creates a new key and stores it in the specified key storage provider. After you create a key by using this function, you can use the NCryptSetProperty function to set its properties; however, the key cannot be used until the NCryptFinalizeKey function is called.

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`); Dynamically allocates temporary or output heap memory.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ntdll!RtlAllocateHeap`, `ntdll!memset`, `ncrypt!NormalizeNteStatus`, `ncrypt!WPP_SF_sDsd`, `ncrypt!DereferenceProvider`, `ncrypt!WPP_SF_PSSDD`, `ntdll!memmove`, `ncrypt!DebugTraceError`, `ncrypt!EtwLogNCryptCreateKeyFailed`, `ncrypt!MSCryptFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (64 across corpus):** `aadcloudap!CertificatePrivateKeyHelper::CreateKey`, `aadcloudap!TokenBindingHelper::IsKeyGuardWithAttestationAvailab`, `aadtb!PrivateKeyNGC::CreateKeyImpl`, `cdp!shared::CertificateFactory::GenerateNewPrivateKey`, `certcli!fsNCryptCreatePersistedKey`, `certcli!myNCCreatePersistedKey`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptCreatePersistedKey(std::uintptr_t hProvider, std::uintptr_t* phKey, const wchar_t* pszAlgId, const wchar_t* pszKeyName, std::uint32_t dwLegacyKeySpec, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProvider` | `std::uintptr_t` | `in` | `8/4B` | The handle of the key storage provider to create the key in. This handle is obtained by using the NCryptOpenStorageProvider function. |
| 1 | `phKey` | `std::uintptr_t*` | `out` | `8/4B` | The address of an NCRYPT_KEY_HANDLE variable that receives the handle of the key. |
| 2 | `pszAlgId` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that contains the identifier of the cryptographic algorithm to create the key. This can be one of the standard CNG Algorithm Identifiers or the identifier for another registered algorithm. |
| 3 | `pszKeyName` | `const wchar_t*` | `in, opt` | `8/4B` | A pointer to a null-terminated Unicode string that contains the name of the key. If this parameter is NULL, this function will create an ephemeral key that is not persisted. |
| 4 | `dwLegacyKeySpec` | `std::uint32_t` | `in` | `4/4B` | A legacy identifier that specifies the type of key. This can be one of the following values: \| Value \| Meaning \| \| ----- \| ------- \| \| AT_KEYEXCHANGE \| The key is a key exchange key. |
| 5 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. This can be zero or a combination of one or more of the following values: \| Value \| Meaning \| \| ----- \| ------- \| \| NCRYPT_MACHINE_KEY_FLAG \| The key applies to the local computer. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following: | Return code | Description | | ----------- | ----------- | | ERROR_SUCCESS | The function was successful.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `NTE_BAD_FLAGS`, `NTE_EXISTS`, `NTE_INVALID_HANDLE`, `NTE_INVALID_PARAMETER`, `NTE_NO_MEMORY`, `NTE_VBS_UNAVAILABLE`, `STATUS_INTEGER_OVERFLOW`, `STATUS_DEVICE_PAPER_EMPTY`, `STATUS_LONGJUMP`, `STATUS_WAIT_2`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uintptr_t phKeyVal{};
const auto res = CbNt::Layers::NCrypt::InvokeNCryptCreatePersistedKey(0ULL, &phKeyVal, L"", L"", 0U, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptCreateProtectionDescriptor`

**Kind:** `Function` | **Ordinal:** `68` | **RVA:** `0x14410` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncryptprotect/nf-ncryptprotect-ncryptcreateprotectiondescriptor)

The NCryptCreateProtectionDescriptor function retrieves a handle to a protection descriptor object.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0xFFFFFFDE`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ncrypt!I_CreateProtectionDescriptor`, `ncrypt!WPP_SF_sDsd`, `ncrypt!NCryptQueryProtectionDescriptorName`, `ncrypt!VerifyStackAvailable`, `ntdll!memset`, `ncrypt!DebugTraceError`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Callers (18 across corpus):** `certpkicmdlet!sub_1800081A8`, `cryptowinrt!Windows::Security::Cryptography::Core::CDataProtecti`, `cryptuiwizard!sub_18001138C`, `efscore!EfsxStreamDpapiNgProtectorDataCreate`, `efscore!PFileWrapInRMSLicense`, `efscore!CDplProtectorTest::Protect`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptCreateProtectionDescriptor(const wchar_t* pwszDescriptorString, std::uint32_t dwFlags, void* phDescriptor)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pwszDescriptorString` | `const wchar_t*` | `in` | `8/4B` | Null-terminated Unicode string that contains a protection descriptor rule string or a registered display name for the rule. |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Flag that specifies whether the string in pwszDescriptorString represents the display name of a protection descriptor and, if so, where in the registry the function should search for the associated protection rule string. |
| 2 | `phDescriptor` | `void*` | `out` | `8/4B` | Pointer to a protection descriptor object handle. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `NTE_INVALID_PARAMETER`, `NTE_BAD_FLAGS`, `NTE_NO_MEMORY`, `NTE_NOT_FOUND`, `S_OK`, `ERROR_FILE_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_NOACCESS`, `ERROR_MORE_DATA`, `STATUS_SINGLE_STEP`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_BREAKPOINT`, `STATUS_BUFFER_OVERFLOW`, `STATUS_NO_MORE_FILES`, `STATUS_WAKE_SYSTEM_DEBUGGER`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeNCryptCreateProtectionDescriptor(L"", 0U, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptDecapsulate`

**Kind:** `Function` | **Ordinal:** `69` | **RVA:** `0x1AC50` | **CC:** `stdcall` | **Min Build:** `26340`

Executes CNG key storage `decapsulate` operation in `ncrypt.dll`; delegates to `ncrypt!ValidateClientKeyHandle`, `ncrypt!DebugTraceError`, `ncrypt!EtwLogNCryptOperationFailed`, `ncrypt!NormalizeNteStatus`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0x40`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ncrypt!WPP_SF_PD`, `ncrypt!ValidateClientKeyHandle`, `ncrypt!DebugTraceError`, `ncrypt!EtwLogNCryptOperationFailed`, `ncrypt!NormalizeNteStatus`
- **Callers (3 across corpus):** `crypt32!ICM_CNGImportKem`, `ncryptsslp!SslpExtractKemSharedKey`, `scksp!KspDecapsulateInternal`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptDecapsulate(std::uintptr_t hKey, std::uint8_t* pbCipherText, std::uint32_t cbCipherText, std::uint8_t* pbSecretKey, std::uint32_t cbSecretKey, std::uint32_t* pcbSecretKey, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hKey` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying key. |
| 1 | `pbCipherText` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing pb cipher text storage. |
| 2 | `cbCipherText` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of cipher text. |
| 3 | `pbSecretKey` | `std::uint8_t*` | `in, opt` | `8/4B` | Pointer (`std::uint8_t*`) referencing pb secret key storage. |
| 4 | `cbSecretKey` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of secret key. |
| 5 | `pcbSecretKey` | `std::uint32_t*` | `in, opt` | `8/4B` | Pointer (`std::uint32_t*`) referencing secret key storage. |
| 6 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_INVALID_PARAMETER`, `NTE_INVALID_HANDLE`, `NTE_NOT_SUPPORTED`, `NTE_UI_REQUIRED`, `NTE_SILENT_CONTEXT`
```cpp
std::uint32_t pcbSecretKeyVal{};
const auto res = CbNt::Layers::NCrypt::InvokeNCryptDecapsulate(0ULL, nullptr, 0U, nullptr, 0U, &pcbSecretKeyVal, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptDecrypt`

**Kind:** `Function` | **Ordinal:** `70` | **RVA:** `0x170C0` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncrypt/nf-ncrypt-ncryptdecrypt)

The NCryptDecrypt function decrypts a block of encrypted data. In `ncrypt.dll`, it accepts 8 parameter(s) (`hKey`, `pbInput`, `cbInput`, `pPaddingInfo` (+4 more)); delegates to `ncrypt!WPP_SF_PD`, `ncrypt!ValidateClientKeyHandle`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0x40`, `dwFlags & 0x13`, `dwFlags & 0x10`; Consults Windows feature-staging gate (`Feature_*` / WIL).
- **Direct Callees:** `ncrypt!WPP_SF_PD`, `ncrypt!ValidateClientKeyHandle`, `ncrypt!DebugTraceError`, `ncrypt!Feature_3913163067__private_IsEnabledDeviceUsageNoInline`, `ncrypt!EtwLogNCryptOperationFailed`, `ncrypt!CertInUseLog`, `ncrypt!NormalizeNteStatus`
- **Callers (24 across corpus):** `certcli!fsNCryptDecrypt`, `certenroll!fsNCryptDecrypt`, `crypt32!ICM_CNGDefaultImportKeyTrans`, `cryptngc!UnwrapNgcContentEncryptionKey`, `cryptowinrt!PersistedDoDecrypt`, `crypttpmeksvc!_TpmActivateAttestationIdentityKey`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptDecrypt(std::uintptr_t hKey, std::uint8_t* pbInput, std::uint32_t cbInput, void* pPaddingInfo, std::uint8_t* pbOutput, std::uint32_t cbOutput, std::uint32_t* pcbResult, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hKey` | `std::uintptr_t` | `in` | `8/4B` | The handle of the key to use to decrypt the data. |
| 1 | `pbInput` | `std::uint8_t*` | `in` | `8/4B` | The address of a buffer that contains the data to be decrypted. The cbInput parameter contains the size of the data to decrypt. For more information, see Remarks. |
| 2 | `cbInput` | `std::uint32_t` | `in` | `4/4B` | The number of bytes in the pbInput buffer to decrypt. |
| 3 | `pPaddingInfo` | `void*` | `in, opt` | `8/4B` | A pointer to a structure that contains padding information. The actual type of structure this parameter points to depends on the value of the dwFlags parameter. This parameter is only used with asymmetric keys and must be NULL otherwise. |
| 4 | `pbOutput` | `std::uint8_t*` | `out` | `8/4B` | The address of a buffer that will receive the decrypted data produced by this function. |
| 5 | `cbOutput` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the pbOutput buffer. This parameter is ignored if the pbOutput parameter is NULL . |
| 6 | `pcbResult` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a DWORD variable that receives the number of bytes copied to the pbOutput buffer. If pbOutput is NULL , this receives the size, in bytes, required for the decrypted data. |
| 7 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Flags that modify function behavior. The allowed set of flags depends on the type of key specified by the hKey parameter. If the key is an asymmetric key, this can be one of the following values. The following value can be used for any key. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `NTE_BAD_FLAGS`, `NTE_BUFFER_TOO_SMALL`, `NTE_INVALID_HANDLE`, `NTE_INVALID_PARAMETER`, `NTE_PERM`, `NTE_UI_REQUIRED`, `NTE_SILENT_CONTEXT`
```cpp
std::uint32_t pcbResultVal{};
const auto res = CbNt::Layers::NCrypt::InvokeNCryptDecrypt(0ULL, nullptr, 0U, nullptr, nullptr, 0U, &pcbResultVal, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptDeleteKey`

**Kind:** `Function` | **Ordinal:** `71` | **RVA:** `0x103D0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncrypt/nf-ncrypt-ncryptdeletekey)

The NCryptDeleteKey function deletes a CNG key. In `ncrypt.dll`, it accepts 2 parameter(s) (`hKey`, `dwFlags`); delegates to `ncrypt!WPP_SF_PD`, `ncrypt!ValidateClientKeyHandle`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0x40`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ncrypt!WPP_SF_PD`, `ncrypt!ValidateClientKeyHandle`, `ncrypt!WPP_SF_sDsd`, `ncrypt!CertInUseMetadataCleanup`, `ncrypt!DebugTraceError`, `ncrypt!EtwLogNCryptOperationFailed`, `ncrypt!DereferenceProvider`, `ncrypt!MSCryptFree`, `ncrypt!NormalizeNteStatus`
- **Callers (78 across corpus):** `aadcloudap!CertificatePrivateKeyHelper::Delete`, `aadcloudap!TokenBindingHelper::DeleteBindingKey`, `aadcloudap!TokenBindingHelper::IsKeyGuardWithAttestationAvailab`, `aadtb!PrivateKeyCertificate::Delete`, `aadtb!Windows::Internal::AAD::BrokerPlugin::UserCertsStati`, `cdp!shared::CertificateFactory::GenerateNewPrivateKey`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptDeleteKey(std::uintptr_t hKey, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hKey` | `std::uintptr_t` | `in` | `8/4B` | The handle of the key to delete. This handle is obtained by using the NCryptOpenKey function. Note The NCryptDeleteKey function deletes the key and frees the handle. Applications may use NCryptFreeObject function to free the handle if NCryptDeleteKey fails. |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Flags that modify function behavior. This can be zero or a combination of values that is specific to each key storage provider. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `NTE_BAD_FLAGS`, `NTE_INVALID_HANDLE`, `NTE_UI_REQUIRED`, `STATUS_NO_DATA_DETECTED`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeNCryptDeleteKey(0ULL, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptDeriveKey`

**Kind:** `Function` | **Ordinal:** `72` | **RVA:** `0x9A90` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncrypt/nf-ncrypt-ncryptderivekey)

The NCryptDeriveKey function derives a key from an NCRYPT_SECRET_HANDLE. This function is intended to be used as part of a secret agreement procedure using persisted secret agreement keys. To derive key material by using a persisted secret instead, use the NCryptKeyDerivation function.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ncrypt!NormalizeNteStatus`, `ncrypt!WPP_SF_PSD`, `ncrypt!DebugTraceError`, `ncrypt!EtwLogNCryptOperationFailed`
- **Callers (13 across corpus):** `certcli!fsNCryptDeriveKey`, `certenroll!fsNCryptDeriveKey`, `cloudap!KerbDerivePkinitReplySeed`, `cloudap!NCryptDeriveKeyAdapter`, `crypt32!I_CNGDefaultEccCmsSharedInfoKDF`, `efscore!EfsDeriveKeyInKsp`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptDeriveKey(std::uintptr_t hSharedSecret, const wchar_t* pwszKDF, void* pParameterList, std::uint8_t* pbDerivedKey, std::uint32_t cbDerivedKey, std::uint32_t* pcbResult, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hSharedSecret` | `std::uintptr_t` | `in` | `8/4B` | The secret handle to create the key from. This handle is currently obtained from the NCryptSecretAgreement function. |
| 1 | `pwszKDF` | `const wchar_t*` | `in, opt` | `8/4B` | A pointer to a null-terminated Unicode string that identifies the *key derivation function* (KDF) to use to derive the key. |
| 2 | `pParameterList` | `void*` | `in, opt` | `8/4B` | The address of a NCryptBufferDesc structure that contains the KDF parameters. This parameter is optional and can be NULL if it is not needed. |
| 3 | `pbDerivedKey` | `std::uint8_t*` | `out, opt` | `8/4B` | The address of a buffer that receives the key. The *cbDerivedKey* parameter contains the size of this buffer. If this parameter is NULL, this function will place the required size, in bytes, in the DWORD pointed to by the *pcbResult* parameter. |
| 4 | `cbDerivedKey` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the *pbDerivedKey* buffer. |
| 5 | `pcbResult` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a DWORD that receives the number of bytes that were copied to the *pbDerivedKey* buffer. If the *pbDerivedKey* parameter is NULL, this function will place the required size, in bytes, in the DWORD pointed to by this parameter. |
| 6 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. This can be zero or the following value: \| Value \| Meaning \| \| ----- \| ------- \| \| KDF_USE_SECRET_AS_HMAC_KEY_FLAG \| The value in *hSharedSecret* will also serve as the HMAC key. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `NTE_INVALID_HANDLE`, `NTE_INVALID_PARAMETER`, `STATUS_LONGJUMP`
```cpp
std::uint32_t pcbResultVal{};
const auto res = CbNt::Layers::NCrypt::InvokeNCryptDeriveKey(0ULL, L"", nullptr, nullptr, 0U, &pcbResultVal, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptDuplicateKeyProtectorHandle`

**Kind:** `Function` | **Ordinal:** `73` | **RVA:** `0x1BF60` | **CC:** `stdcall` | **x86 stack:** `12B`

Duplicates key protector handle within the CNG key storage; delegates to `ncrypt!DebugTraceError`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ncrypt!WPP_SF_qD`, `ncrypt!DebugTraceError`
- **Callers (1 across corpus):** `ncrypt!CNG_DuplicateDescriptor`
- **Signature:** `std::uint32_t CBNT_WINAPI NCryptDuplicateKeyProtectorHandle(std::uintptr_t contextValue, std::int64_t* outInt64, std::uintptr_t contextValue2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 1 | `outInt64` | `std::int64_t*` | `out` | `8/4B` | Pointer (`std::int64_t*`) to caller-supplied storage receiving out int64 on output. |
| 2 | `contextValue2` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value2. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `NTE_INVALID_PARAMETER`
```cpp
std::int64_t outInt64Val{};
const auto res = CbNt::Layers::NCrypt::InvokeNCryptDuplicateKeyProtectorHandle(0ULL, &outInt64Val, 0ULL);
if (res.has_value()) { /* consume *res */ }
```

### `ncrypt!NCryptEncapsulate`

**Kind:** `Function` | **Ordinal:** `74` | **RVA:** `0x1AE40` | **CC:** `stdcall` | **Min Build:** `26340`

Executes CNG key storage `encapsulate` operation in `ncrypt.dll`; delegates to `ncrypt!ValidateClientKeyHandle`, `ncrypt!DebugTraceError`, `ncrypt!EtwLogNCryptOperationFailed`, `ncrypt!NormalizeNteStatus`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0x40`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ncrypt!WPP_SF_PD`, `ncrypt!ValidateClientKeyHandle`, `ncrypt!DebugTraceError`, `ncrypt!EtwLogNCryptOperationFailed`, `ncrypt!NormalizeNteStatus`
- **Callers (2 across corpus):** `ncryptsslp!SslpExtractKemSharedKey`, `scksp!KspEncapsulateInternal`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptEncapsulate(std::uintptr_t hKey, std::uint8_t* pbSecretKey, std::uint32_t cbSecretKey, std::uint32_t* pcbSecretKey, std::uint8_t* pbCipherText, std::uint32_t cbCipherText, std::uint32_t* pcbCipherText, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hKey` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying key. |
| 1 | `pbSecretKey` | `std::uint8_t*` | `in, opt` | `8/4B` | Pointer (`std::uint8_t*`) referencing pb secret key storage. |
| 2 | `cbSecretKey` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of secret key. |
| 3 | `pcbSecretKey` | `std::uint32_t*` | `in, opt` | `8/4B` | Pointer (`std::uint32_t*`) referencing secret key storage. |
| 4 | `pbCipherText` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing pb cipher text storage. |
| 5 | `cbCipherText` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of cipher text. |
| 6 | `pcbCipherText` | `std::uint32_t*` | `in` | `8/4B` | Pointer (`std::uint32_t*`) referencing cipher text storage. |
| 7 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_INVALID_PARAMETER`, `NTE_INVALID_HANDLE`, `NTE_NOT_SUPPORTED`, `NTE_UI_REQUIRED`, `NTE_SILENT_CONTEXT`
```cpp
std::uint32_t pcbSecretKeyVal{};
std::uint32_t pcbCipherTextVal{};
const auto res = CbNt::Layers::NCrypt::InvokeNCryptEncapsulate(0ULL, nullptr, 0U, &pcbSecretKeyVal, nullptr, 0U, &pcbCipherTextVal, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptEncrypt`

**Kind:** `Function` | **Ordinal:** `75` | **RVA:** `0x10580` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncrypt/nf-ncrypt-ncryptencrypt)

The NCryptEncrypt function encrypts a block of data. In `ncrypt.dll`, it accepts 8 parameter(s) (`hKey`, `pbInput`, `cbInput`, `pPaddingInfo` (+4 more)); delegates to `ncrypt!WPP_SF_PD`, `ncrypt!ValidateClientKeyHandle`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0x40`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ncrypt!WPP_SF_PD`, `ncrypt!ValidateClientKeyHandle`, `ncrypt!NormalizeNteStatus`, `ncrypt!DebugTraceError`, `ncrypt!EtwLogNCryptOperationFailed`, `ncrypt!WPP_SF_sDsd`
- **Callers (19 across corpus):** `certcli!fsNCryptEncrypt`, `certenroll!fsNCryptEncrypt`, `cryptowinrt!CNgcDeriveSharedSecretOperation::DoWork`, `cryptowinrt!Windows::Security::Cryptography::Core::CAsymmetricPe`, `cryptowinrt!Windows::Security::Credentials::CKeyCredential::Retr`, `ncryptsslp!TlsEncryptPreMasterKey`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptEncrypt(std::uintptr_t hKey, std::uint8_t* pbInput, std::uint32_t cbInput, void* pPaddingInfo, std::uint8_t* pbOutput, std::uint32_t cbOutput, std::uint32_t* pcbResult, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hKey` | `std::uintptr_t` | `in` | `8/4B` | The handle of the key to use to encrypt the data. |
| 1 | `pbInput` | `std::uint8_t*` | `in` | `8/4B` | The address of a buffer that contains the data to be encrypted. The cbInput parameter contains the size of the data to encrypt. For more information, see Remarks. |
| 2 | `cbInput` | `std::uint32_t` | `in` | `4/4B` | The number of bytes in the pbInput buffer to encrypt. |
| 3 | `pPaddingInfo` | `void*` | `in, opt` | `8/4B` | A pointer to a structure that contains padding information. The actual type of structure this parameter points to depends on the value of the dwFlags parameter. This parameter is only used with asymmetric keys and must be NULL otherwise. |
| 4 | `pbOutput` | `std::uint8_t*` | `out` | `8/4B` | The address of a buffer that will receive the encrypted data produced by this function. |
| 5 | `cbOutput` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the pbOutput buffer. This parameter is ignored if the pbOutput parameter is NULL . |
| 6 | `pcbResult` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a DWORD variable that receives the number of bytes copied to the pbOutput buffer. If pbOutput is NULL , this receives the size, in bytes, required for the ciphertext. |
| 7 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Flags that modify function behavior. The allowed set of flags depends on the type of key specified by the hKey parameter. If the key is an asymmetric key, this can be one of the following values. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `NTE_BAD_FLAGS`, `NTE_BAD_KEY_STATE`, `NTE_BUFFER_TOO_SMALL`, `NTE_INVALID_HANDLE`, `NTE_INVALID_PARAMETER`, `NTE_UI_REQUIRED`, `NTE_SILENT_CONTEXT`
```cpp
std::uint32_t pcbResultVal{};
const auto res = CbNt::Layers::NCrypt::InvokeNCryptEncrypt(0ULL, nullptr, 0U, nullptr, nullptr, 0U, &pcbResultVal, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptEnumAlgorithms`

**Kind:** `Function` | **Ordinal:** `76` | **RVA:** `0x1AD0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncrypt/nf-ncrypt-ncryptenumalgorithms)

The NCryptEnumAlgorithms function obtains the names of the algorithms that are supported by the specified key storage provider.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0x40`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ncrypt!ValidateAndReferenceProvider`, `ncrypt!SafeAllocaAllocateFromHeap`, `ncrypt!MSCryptAddMemoryBuffer`, `ncrypt!NormalizeNteStatus`, `ncrypt!WPP_SF_PDD`, `ncrypt!WPP_SF_sDsd`, `ncrypt!DebugTraceError`, `ncrypt!DereferenceProvider`, `ncrypt!MSCryptFree`
- **Callers (2 across corpus):** `certca!myNCEnumAlgorithms`, `certenroll!myNCEnumAlgorithms`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptEnumAlgorithms(std::uintptr_t hProvider, std::uint32_t dwAlgOperations, std::uint32_t* pdwAlgCount, void** ppAlgList, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProvider` | `std::uintptr_t` | `in` | `8/4B` | The handle of the key storage provider to enumerate the algorithms for. This handle is obtained with the NCryptOpenStorageProvider function. |
| 1 | `dwAlgOperations` | `std::uint32_t` | `in` | `4/4B` | A set of values that determine which algorithm classes to enumerate. This can be zero or a combination of one or more of the following values. If dwAlgOperations is zero, all algorithms are enumerated. |
| 2 | `pdwAlgCount` | `std::uint32_t*` | `out` | `8/4B` | The address of a DWORD that receives the number of elements in the ppAlgList array. |
| 3 | `ppAlgList` | `void**` | `out` | `8/4B` | The address of an NCryptAlgorithmName structure pointer that receives an array of the registered algorithm names. |
| 4 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Flags that modify function behavior. This can be zero (0) or the following value. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `NTE_BAD_FLAGS`, `NTE_INVALID_HANDLE`, `NTE_INVALID_PARAMETER`, `NTE_NO_MEMORY`, `STATUS_DEVICE_PAPER_EMPTY`, `STATUS_CANNOT_GRANT_REQUESTED_OPLOCK`, `STATUS_NO_DATA_DETECTED`, `STATUS_WAIT_2`, `STATUS_LONGJUMP`
```cpp
std::uint32_t pdwAlgCountVal{};
void* ppAlgListOut = nullptr;
const auto res = CbNt::Layers::NCrypt::InvokeNCryptEnumAlgorithms(0ULL, 0U, &pdwAlgCountVal, &ppAlgListOut, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptEnumKeys`

**Kind:** `Function` | **Ordinal:** `77` | **RVA:** `0x2660` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncrypt/nf-ncrypt-ncryptenumkeys)

The NCryptEnumKeys function obtains the names of the keys that are stored by the provider.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0x40`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ncrypt!WPP_SF_PSD`, `ncrypt!ValidateAndReferenceProvider`, `ncrypt!SafeAllocaAllocateFromHeap`, `ncrypt!MSCryptAddMemoryBuffer`, `ncrypt!NormalizeNteStatus`, `ncrypt!DereferenceProvider`, `ncrypt!WPP_SF_sDsd`, `ncrypt!MSCryptFree`, `ncrypt!DebugTraceError`
- **Callers (31 across corpus):** `certenroll!myNCEnumKeys`, `certprop!I_ReaderListCngPopulateCredsViaContainerEnumeration`, `cngprovider!CCCNGProvider::_drr_NgKspLoad`, `crypt32!CNGFindContainerAndSetKeyProvInfo`, `cryptngc!<lambda_0cdd00fcf549bea2ee2c1016e52bb9ee>::operator(`, `cryptngc!I_NgcGetContainerDecryptionKeyName`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptEnumKeys(std::uintptr_t hProvider, const wchar_t* pszScope, void** ppKeyName, void** ppEnumState, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProvider` | `std::uintptr_t` | `in` | `8/4B` | The handle of the key storage provider to enumerate the keys for. This handle is obtained with the NCryptOpenStorageProvider function. |
| 1 | `pszScope` | `const wchar_t*` | `in, opt` | `8/4B` | This parameter is not currently used and must be NULL . |
| 2 | `ppKeyName` | `void**` | `out` | `8/4B` | The address of a pointer to an NCryptKeyName structure that receives the name of the retrieved key. When the application has finished using this memory, free it by calling the NCryptFreeBuffer function. |
| 3 | `ppEnumState` | `void**` | `inout` | `8/4B` | The address of a VOID pointer that receives enumeration state information that is used in subsequent calls to this function. |
| 4 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Flags that modify function behavior. This can be zero or a combination of one or more of the following values. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `NTE_BAD_FLAGS`, `NTE_INVALID_HANDLE`, `NTE_INVALID_PARAMETER`, `NTE_NO_MEMORY`, `NTE_NO_MORE_ITEMS`, `NTE_SILENT_CONTEXT`, `NTE_FAIL`, `STATUS_LONGJUMP`, `STATUS_DEVICE_PAPER_EMPTY`, `STATUS_CANNOT_GRANT_REQUESTED_OPLOCK`, `STATUS_NO_DATA_DETECTED`, `STATUS_WAIT_2`
```cpp
void* ppKeyNameOut = nullptr;
void* ppEnumStateOut = nullptr;
const auto res = CbNt::Layers::NCrypt::InvokeNCryptEnumKeys(0ULL, L"", &ppKeyNameOut, &ppEnumStateOut, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptEnumStorageProviders`

**Kind:** `Function` | **Ordinal:** `78` | **RVA:** `0x14980` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncrypt/nf-ncrypt-ncryptenumstorageproviders)

The NCryptEnumStorageProviders function obtains the names of the registered key storage providers.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0xFFFFFFBF`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptResolveProviders`, `ncrypt!SafeAllocaAllocateFromHeap`, `ntdll!memmove`, `ncrypt!NormalizeNteStatus`, `ncrypt!WPP_SF_sDsd`, `bcrypt!BCryptFreeBuffer`, `ncrypt!DebugTraceError`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (6 across corpus):** `certca!myNCEnumStorageProviders`, `certenroll!myGetProviderTypeFromProviderName`, `certenroll!myNCEnumStorageProviders`, `certenroll!CertEnroll::CCspInformations::p_AddCNGCsps`, `certenroll!CertEnroll::CCspInformation::p_InitializeFromName`, `crypt32!I_CryptCNGFindCertificateKeyProvInfo`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptEnumStorageProviders(std::uint32_t* pdwProviderCount, void** ppProviderList, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pdwProviderCount` | `std::uint32_t*` | `out` | `8/4B` | The address of a DWORD to receive the number of elements in the ppProviderList array. |
| 1 | `ppProviderList` | `void**` | `out` | `8/4B` | The address of an NCryptProviderName structure pointer to receive an array of the registered key storage provider names. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Flags that modify function behavior. This can be zero (0) or the following value. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `NTE_BAD_FLAGS`, `NTE_INVALID_PARAMETER`, `NTE_NO_MEMORY`, `STATUS_DEVICE_PAPER_EMPTY`, `STATUS_WAIT_2`, `STATUS_REPARSE_GLOBAL`, `STATUS_ABANDONED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_NO_MEMORY`, `STATUS_INTERNAL_ERROR`, `STATUS_BUFFER_OVERFLOW`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`
```cpp
std::uint32_t pdwProviderCountVal{};
void* ppProviderListOut = nullptr;
const auto res = CbNt::Layers::NCrypt::InvokeNCryptEnumStorageProviders(&pdwProviderCountVal, &ppProviderListOut, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptExportKey`

**Kind:** `Function` | **Ordinal:** `79` | **RVA:** `0x10E30` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncrypt/nf-ncrypt-ncryptexportkey)

The NCryptExportKey function exports a CNG key to a memory BLOB. In `ncrypt.dll`, it accepts 8 parameter(s) (`hKey`, `hExportKey`, `pszBlobType`, `pParameterList` (+4 more)); delegates to `ncrypt!NormalizeNteStatus`, `ncrypt!WPP_SF_sDsd`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0x40`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ncrypt!NormalizeNteStatus`, `ncrypt!WPP_SF_sDsd`, `ncrypt!EtwLogNCryptOperationFailed`, `ncrypt!WPP_SF_PPSD`, `ncrypt!ValidateClientKeyHandle`, `ncrypt!DebugTraceError`
- **Callers (76 across corpus):** `aadcloudap!CryptoHelper::ExportRsaPublicKey`, `aadwamextension!CryptoHelper::ExportRsaPublicKey`, `cdp!shared::CertificateFactory::ConvertCertificatePrivat`, `certcli!fsNCryptExportKey`, `certenroll!fsNCryptExportKey`, `certenroll!myNCExportKey`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptExportKey(std::uintptr_t hKey, std::uintptr_t hExportKey, const wchar_t* pszBlobType, void* pParameterList, std::uint8_t* pbOutput, std::uint32_t cbOutput, std::uint32_t* pcbResult, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hKey` | `std::uintptr_t` | `in` | `8/4B` | A handle of the key to export. |
| 1 | `hExportKey` | `std::uintptr_t` | `in, opt` | `8/4B` | A handle to a cryptographic key of the destination user. The key data within the exported key BLOB is encrypted by using this key. This ensures that only the destination user is able to make use of the key BLOB. |
| 2 | `pszBlobType` | `const wchar_t*` | `in, opt` | `8/4B` | A null-terminated Unicode string that contains an identifier that specifies the type of BLOB to export. |
| 3 | `pParameterList` | `void*` | `in, opt` | `8/4B` | The address of an NCryptBufferDesc structure that receives parameter information for the key. This parameter can be NULL if this information is not needed. |
| 4 | `pbOutput` | `std::uint8_t*` | `out, opt` | `8/4B` | The address of a buffer that receives the key BLOB. The _cbOutput_ parameter contains the size of this buffer. If this parameter is NULL, this function will place the required size, in bytes, in the DWORD pointed to by the _pcbResult_ parameter. |
| 5 | `cbOutput` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the *pbOutput* buffer. |
| 6 | `pcbResult` | `std::uint32_t*` | `out` | `8/4B` | The address of a DWORD variable that receives the number of bytes copied to the *pbOutput* buffer. If the *pbOutput* parameter is NULL, this function will place the required size, in bytes, in the DWORD pointed to by this parameter. |
| 7 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Flags that modify function behavior. This can be zero or a combination of one or more of the following values. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `NTE_BAD_FLAGS`, `NTE_BAD_KEY_STATE`, `NTE_BAD_TYPE`, `NTE_INVALID_HANDLE`, `NTE_INVALID_PARAMETER`, `STATUS_CANNOT_GRANT_REQUESTED_OPLOCK`, `STATUS_NO_DATA_DETECTED`, `STATUS_LONGJUMP`, `STATUS_WAIT_2`
```cpp
std::uint32_t pcbResultVal{};
const auto res = CbNt::Layers::NCrypt::InvokeNCryptExportKey(0ULL, 0ULL, L"", nullptr, nullptr, 0U, &pcbResultVal, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptFinalizeKey`

**Kind:** `Function` | **Ordinal:** `80` | **RVA:** `0x10C90` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncrypt/nf-ncrypt-ncryptfinalizekey)

The NCryptFinalizeKey function completes a CNG key storage key. The key cannot be used until this function has been called.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0x40`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ncrypt!NormalizeNteStatus`, `ncrypt!DebugTraceError`, `ncrypt!EtwLogNCryptOperationFailed`, `ncrypt!WPP_SF_PD`
- **Callers (76 across corpus):** `aadcloudap!CertificatePrivateKeyHelper::CreateKey`, `aadtb!PrivateKeyNGC::CreateKeyImpl`, `cdp!shared::CertificateFactory::GenerateNewPrivateKey`, `certcli!fsNCryptFinalizeKey`, `certenroll!fsNCryptFinalizeKey`, `certenroll!myNCFinalizeKey`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptFinalizeKey(std::uintptr_t hKey, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hKey` | `std::uintptr_t` | `in` | `8/4B` | The handle of the key to complete. This handle is obtained by calling the NCryptCreatePersistedKey function. |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Flags that modify function behavior. This can be zero or a combination of one or more of the following values. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `NTE_BAD_FLAGS`, `NTE_INVALID_HANDLE`, `NTE_UI_REQUIRED`, `NTE_SILENT_CONTEXT`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeNCryptFinalizeKey(0ULL, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptFreeBuffer`

**Kind:** `Function` | **Ordinal:** `81` | **RVA:** `0xA8E0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncrypt/nf-ncrypt-ncryptfreebuffer)

The NCryptFreeBuffer function releases a block of memory allocated by a CNG key storage provider.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ncrypt!WPP_SF_q`, `ncrypt!MSCryptRemoveMemoryBuffer`, `ncrypt!DereferenceProvider`, `ncrypt!MSCryptFree`
- **Callers (47 across corpus):** `certca!myNCFreeBuffer`, `certenroll!myNCFreeBuffer`, `certprop!I_ReaderListCngPopulateCredsViaContainerEnumeration`, `cngprovider!CCCNGProvider::_drr_NgKspLoad`, `crypt32!I_CryptCNGFindCertificateKeyProvInfo`, `crypt32!CNGFindContainerAndSetKeyProvInfo`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptFreeBuffer(void* pvInput)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pvInput` | `void*` | `in` | `8/4B` | The address of the memory to be released. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `NTE_INVALID_PARAMETER`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeNCryptFreeBuffer(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptFreeObject`

**Kind:** `Function` | **Ordinal:** `82` | **RVA:** `0x7660` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncrypt/nf-ncrypt-ncryptfreeobject)

The NCryptFreeObject function frees a CNG key storage object. In `ncrypt.dll`, it accepts 1 parameter(s) (`hObject`); transitions via `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`); Dispatches `switch (*(UINT32 *)hObject)` across 3 case(s) (incl. `0x44440001`, `0x44440002`, `0x44440003`).
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ncrypt!EtwLogNCryptCertInUse`, `ncrypt!DereferenceProvider`, `ncrypt!WPP_SF_sDsd`, `ncrypt!NormalizeNteStatus`, `ntdll!RtlFreeHeap`, `ncrypt!WPP_SF_P`, `ncrypt!MSCryptFree`, `kernelbase!GetProcessHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (533 across corpus):** `aadcloudap!P2PCertificatesHelper::AclCertificateForNetworkServi`, `aadcloudap!CacheNGCPinAndGetCertificate`, `aadcloudap!CertificatePrivateKeyHelper::Create`, `aadcloudap!CertificatePrivateKeyHelper::CreateKey`, `aadcloudap!CertificatePrivateKeyHelper::CreateNew`, `aadcloudap!TokenBindingHelper::DeleteBindingKey`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptFreeObject(std::uintptr_t hObject)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hObject` | `std::uintptr_t` | `in` | `8/4B` | The handle of the object to free. This can be either a provider handle ( NCRYPT_PROV_HANDLE ) or a key handle ( NCRYPT_KEY_HANDLE ). |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `NTE_INVALID_HANDLE`, `STATUS_LONGJUMP`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeNCryptFreeObject(0ULL);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptGetProperty`

**Kind:** `Function` | **Ordinal:** `83` | **RVA:** `0x8960` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncrypt/nf-ncrypt-ncryptgetproperty)

The NCryptGetProperty function retrieves the value of a named property for a key storage object.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ncrypt!WPP_SF_sDsd`, `ncrypt!WPP_SF_PSD`, `ncrypt!SafeAllocaAllocateFromHeap`, `ncrypt!DereferenceProvider`, `ncrypt!MSCryptFree`, `ncrypt!EtwLogNCryptOperationFailed`, `ncrypt!NormalizeNteStatus`, `ncrypt!DeserializeCurveNameList`, `ncrypt!ValidateAndReferenceProvider`, `ncrypt!DebugTraceError`
- **Callers (312 across corpus):** `aadcloudap!CacheNGCPinAndGetCertificate`, `aadcloudap!P2PCertificatesHelper::GetSecurityDescriptor`, `autopilot!Microsoft::Windows::Autopilot::HardwareInfo::GetTpmE`, `biocredprov!<lambda_7592bb4096f89f3f5d2dfc2d8f834ebc>::operator(`, `biocredprov!NgcUtils::GetSmartCardReaderAndContainerNameInternal`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptGetProperty(std::uintptr_t hObject, const wchar_t* pszProperty, std::uint8_t* pbOutput, std::uint32_t cbOutput, std::uint32_t* pcbResult, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hObject` | `std::uintptr_t` | `in` | `8/4B` | The handle of the object to get the property for. This can be a provider handle (NCRYPT_PROV_HANDLE) or a key handle (NCRYPT_KEY_HANDLE). |
| 1 | `pszProperty` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that contains the name of the property to retrieve. This can be one of the predefined Key Storage Property Identifiers or a custom property identifier. |
| 2 | `pbOutput` | `std::uint8_t*` | `out` | `8/4B` | The address of a buffer that receives the property value. The _cbOutput_ parameter contains the size of this buffer. |
| 3 | `cbOutput` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the _pbOutput_ buffer. |
| 4 | `pcbResult` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a DWORD variable that receives the number of bytes that were copied to the _pbOutput_ buffer. If the _pbOutput_ parameter is NULL, the size, in bytes, required for the buffer is placed in the location pointed to by this parameter. |
| 5 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Flags that modify function behavior. This can be zero or the following value. For the NCRYPT_SECURITY_DESCR_PROPERTY property, this parameter must also contain one of the following values, which identifies the part of the security descriptor to retrieve. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `NTE_BAD_FLAGS`, `NTE_INVALID_HANDLE`, `NTE_INVALID_PARAMETER`, `NTE_NO_MEMORY`, `NTE_NOT_SUPPORTED`, `NTE_BUFFER_TOO_SMALL`, `S_OK`, `NTE_SILENT_CONTEXT`, `STATUS_PLUGPLAY_QUERY_VETOED`, `STATUS_CANNOT_GRANT_REQUESTED_OPLOCK`
```cpp
std::uint32_t pcbResultVal{};
const auto res = CbNt::Layers::NCrypt::InvokeNCryptGetProperty(0ULL, L"", nullptr, 0U, &pcbResultVal, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptGetProtectionDescriptorInfo`

**Kind:** `Function` | **Ordinal:** `84` | **RVA:** `0x1C020` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncryptprotect/nf-ncryptprotect-ncryptgetprotectiondescriptorinfo)

The NCryptGetProtectionDescriptorInfo function retrieves a protection descriptor rule string.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ncrypt!CNG_DescriptorInfoToString`, `ncrypt!DebugTraceError`
- **Callers (6 across corpus):** `efscore!EfsxStreamExtractDpapiNgFileKey`, `efswrt!I_StreamOutputCallbackEx`, `efswrt!I_UnprotectSecret`, `fveapi!CFveApiBase::GetProtectionDescriptorFromDpapiNgInfo`, `fveapibase!CFveApiBase::GetProtectionDescriptorFromDpapiNgInfo`, `laps!GetNcryptSidProtectionString`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptGetProtectionDescriptorInfo(void* hDescriptor, const void* pMemPara, std::uint32_t dwInfoType, void** ppvInfo)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hDescriptor` | `void*` | `in` | `8/4B` | Protection descriptor handle created by calling NCryptCreateProtectionDescriptor . |
| 1 | `pMemPara` | `const void*` | `in, opt` | `8/4B` | Pointer to an NCRYPT_ALLOC_PARA structure that you can use to specify custom memory management functions. |
| 2 | `dwInfoType` | `std::uint32_t` | `in` | `4/4B` | Specifies how to return descriptor information to the ppvInfo parameter. This can be the following value: |
| 3 | `ppvInfo` | `void**` | `out` | `8/4B` | Pointer to the descriptor information. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `NTE_INVALID_PARAMETER`, `NTE_NOT_SUPPORTED`, `NTE_INVALID_HANDLE`, `S_OK`
```cpp
void* ppvInfoOut = nullptr;
const auto res = CbNt::Layers::NCrypt::InvokeNCryptGetProtectionDescriptorInfo(nullptr, nullptr, 0U, &ppvInfoOut);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptImportKey`

**Kind:** `Function` | **Ordinal:** `85` | **RVA:** `0x3510` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncrypt/nf-ncrypt-ncryptimportkey)

The NCryptImportKey function imports a Cryptography API: Next Generation (CNG) key from a memory BLOB.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `Feature_PKCS11_Shielded_Secrets__private_featureState & 0x10`, `dwFlags & 0x40`; Consults Windows feature-staging gate (`Feature_*` / WIL).
- **Direct Callees:** `ncrypt!WPP_SF_PSD`, `ncrypt!ValidateAndReferenceProvider`, `ncrypt!Feature_PKCS11_Shielded_Secrets__private_ReportUsageFall`, `ntdll!wcscmp`, `ncrypt!SafeAllocaAllocateFromHeap`, `ncrypt!NormalizeNteStatus`, `ncrypt!ConvertLegacyRsaPublicBlob`, `ncrypt!WPP_SF_sDsd`, `ncrypt!DereferenceProvider`, `ncrypt!VerifyStackAvailable`
- **Callers (72 across corpus):** `aadcloudap!DelegationTokenHelper::ImportPublicKey`, `aadcloudap!DelegationTokenHelper::ValidateSignature`, `certcli!fsNCryptImportKey`, `certenroll!CertEnroll::CX509PublicKey::InitializeFromEncodedPub`, `certenroll!fsNCryptImportKey`, `certenroll!myCopyKeysUsingPKCS8`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptImportKey(std::uintptr_t hProvider, std::uintptr_t hImportKey, const wchar_t* pszBlobType, void* pParameterList, std::uintptr_t* phKey, std::uint8_t* pbData, std::uint32_t cbData, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProvider` | `std::uintptr_t` | `in` | `8/4B` | The handle of the key storage provider. |
| 1 | `hImportKey` | `std::uintptr_t` | `in, opt` | `8/4B` | The handle of the cryptographic key with which the key data within the imported key BLOB was encrypted. |
| 2 | `pszBlobType` | `const wchar_t*` | `in` | `8/4B` | A null-terminated Unicode string that contains an identifier that specifies the format of the key BLOB. These formats are specific to a particular key storage provider. For the BLOB formats supported by Microsoft providers, see Remarks. |
| 3 | `pParameterList` | `void*` | `in, opt` | `8/4B` | The address of an NCryptBufferDesc structure that points to an array of buffers that contain parameter information for the key. |
| 4 | `phKey` | `std::uintptr_t*` | `out` | `8/4B` | The address of an NCRYPT_KEY_HANDLE variable that receives the handle of the key. When you have finished using this handle, release it by passing it to the NCryptFreeObject function. |
| 5 | `pbData` | `std::uint8_t*` | `in` | `8/4B` | The address of a buffer that contains the key BLOB to be imported. The _cbData_ parameter contains the size of this buffer. |
| 6 | `cbData` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the _pbData_ buffer. |
| 7 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Flags that modify function behavior. This can be zero or a combination of one or more of the following values. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following: | Return code | Description | |--------|--------| | ERROR_SUCCESS | The function was successful.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `NTE_BAD_FLAGS`, `NTE_EXISTS`, `NTE_INVALID_HANDLE`, `NTE_INVALID_PARAMETER`, `NTE_NO_MEMORY`, `NTE_VBS_UNAVAILABLE`, `NTE_VBS_CANNOT_DECRYPT_KEY`, `NTE_UI_REQUIRED`, `NTE_SILENT_CONTEXT`
```cpp
std::uintptr_t phKeyVal{};
const auto res = CbNt::Layers::NCrypt::InvokeNCryptImportKey(0ULL, 0ULL, L"", nullptr, &phKeyVal, nullptr, 0U, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptIsAlgSupported`

**Kind:** `Function` | **Ordinal:** `86` | **RVA:** `0x159F0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncrypt/nf-ncrypt-ncryptisalgsupported)

The NCryptIsAlgSupported function determines if a CNG key storage provider supports a specific cryptographic algorithm.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0x40`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ncrypt!ValidateAndReferenceProvider`, `ncrypt!DereferenceProvider`, `ncrypt!NormalizeNteStatus`, `ncrypt!WPP_SF_sDsd`, `ncrypt!WPP_SF_PSD`, `ncrypt!DebugTraceError`
- **Callers (4 across corpus):** `dmcmnutils!DmGetTpmIsAlgorithmSupported`, `ngcpopkeysrv!sub_180026494`, `webauthn!_GetTpmAlgCapability`, `webauthn!_GetTpmAlgCapability_0`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptIsAlgSupported(std::uintptr_t hProvider, const wchar_t* pszAlgId, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProvider` | `std::uintptr_t` | `in` | `8/4B` | The handle of the key storage provider. This handle is obtained with the NCryptOpenStorageProvider function. |
| 1 | `pszAlgId` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that identifies the cryptographic algorithm in question. This can be one of the standard CNG Algorithm Identifiers or the identifier for another registered algorithm. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Flags that modify function behavior. This can be zero (0) or the following value. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `NTE_BAD_FLAGS`, `NTE_INVALID_HANDLE`, `NTE_INVALID_PARAMETER`, `NTE_NOT_SUPPORTED`, `STATUS_CANNOT_GRANT_REQUESTED_OPLOCK`, `STATUS_NO_DATA_DETECTED`, `STATUS_LONGJUMP`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeNCryptIsAlgSupported(0ULL, L"", 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptIsKeyHandle`

**Kind:** `Function` | **Ordinal:** `87` | **RVA:** `0x109C0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncrypt/nf-ncrypt-ncryptiskeyhandle)

The NCryptIsKeyHandle function determines if the specified handle is a CNG key handle.

- **Internal Behavior / Modes:** Thin forwarding/tail-call wrapper delegating directly to inner implementation.
- **Direct Callees:** `ncrypt!ValidateClientKeyHandle`
- **Callers (53 across corpus):** `aadcloudap!P2PCertificatesHelper::GetSecurityDescriptor`, `aadcloudap!P2PCertificatesHelper::SetSecurityDescriptor`, `certca!myGetIsSigningCertificate`, `certcli!microsoft::fs::cryptography::CryptoUtil::IsPaddingRe`, `certcli!microsoft::fs::cryptography::CryptoUtil::VerifyPubli`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptIsKeyHandle(std::uintptr_t hKey)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hKey` | `std::uintptr_t` | `in` | `8/4B` | The handle of the key to test. |

- **Returns:** Returns a nonzero value if the handle is a key handle or zero otherwise.
- **Possible Error / Status Codes:** `Propagates return/error status from invoked callee(s)`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeNCryptIsKeyHandle(0ULL);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptKeyDerivation`

**Kind:** `Function` | **Ordinal:** `88` | **RVA:** `0x109E0` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncrypt/nf-ncrypt-ncryptkeyderivation)

The NCryptKeyDerivation function derives a key by invoking a Key Derivation Function (KDF), with all parameters explicitly being provided. It is similar in functionality to NCryptDeriveKey but directly invokes a KDF algorithm, so does not require a NCRYPT_SECRET_HANDLE value as input.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0x40`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ncrypt!WPP_SF_PD`, `ncrypt!ValidateClientKeyHandle`, `ncrypt!NormalizeNteStatus`, `ncrypt!WPP_SF_sDsd`, `ncrypt!EtwLogNCryptOperationFailed`, `ncrypt!DebugTraceError`
- **Callers (3 across corpus):** `edgehtml!CIEKeyGenerator::GetKeyMaterial`, `mshtml!CIEKeyGenerator::GetKeyMaterial`, `ngcpopkeysrv!sub_180023B70`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptKeyDerivation(std::uintptr_t hKey, void* pParameterList, std::uint8_t* pbDerivedKey, std::uint32_t cbDerivedKey, std::uint32_t* pcbResult, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hKey` | `std::uintptr_t` | `in` | `8/4B` | Handle of the key derivation function (KDF) key. |
| 1 | `pParameterList` | `void*` | `in, opt` | `8/4B` | The address of an NCryptBufferDesc structure that contains the KDF parameters. The parameters can be specific to a key derivation function (KDF) or generic. |
| 2 | `pbDerivedKey` | `std::uint8_t*` | `out` | `8/4B` | Address of a buffer that receives the key. The *cbDerivedKey* parameter contains the size, in bytes, of the key buffer. |
| 3 | `cbDerivedKey` | `std::uint32_t` | `in` | `4/4B` | Size, in bytes, of the buffer pointed to by the *pbDerivedKey* parameter. |
| 4 | `pcbResult` | `std::uint32_t*` | `out` | `8/4B` | Pointer to a DWORD that receives the number of bytes copied to the buffer pointed to by the *pbDerivedKey* parameter. |
| 5 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. This can be zero or a combination of one or more of the following values. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `NTE_INVALID_HANDLE`, `NTE_INVALID_PARAMETER`, `NTE_NO_MEMORY`, `NTE_NOT_SUPPORTED`, `STATUS_CANNOT_GRANT_REQUESTED_OPLOCK`, `STATUS_NO_DATA_DETECTED`, `STATUS_LONGJUMP`, `STATUS_WAIT_2`
```cpp
std::uint32_t pcbResultVal{};
const auto res = CbNt::Layers::NCrypt::InvokeNCryptKeyDerivation(0ULL, nullptr, nullptr, 0U, &pcbResultVal, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptNotifyChangeKey`

**Kind:** `Function` | **Ordinal:** `89` | **RVA:** `0x1B050` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncrypt/nf-ncrypt-ncryptnotifychangekey)

The NCryptNotifyChangeKey function creates or removes a key change notification. The handle provided by this function is the same handle that is returned by the FindFirstChangeNotification function. You use the wait functions to wait for the notification handle to be signaled.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ncrypt!WPP_SF_PD`, `ncrypt!ValidateAndReferenceProvider`, `ncrypt!DebugTraceError`, `ncrypt!DereferenceProvider`, `ncrypt!NormalizeNteStatus`
- **Callers (1 across corpus):** `dimsjob!CKspWatcher::~CKspWatcher`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptNotifyChangeKey(std::uintptr_t hProvider, HANDLE* phEvent, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProvider` | `std::uintptr_t` | `in` | `8/4B` | The handle of the key storage provider. This handle is obtained by using the NCryptOpenStorageProvider function. |
| 1 | `phEvent` | `HANDLE*` | `inout` | `8/4B` | The address of a HANDLE variable that either receives or contains the key change notification event handle. This is the same handle that is returned by the FindFirstChangeNotification function. For more information, see the dwFlags parameter description. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. This parameter contains a combination of one or more of the following values. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `NTE_BAD_FLAGS`, `NTE_INVALID_HANDLE`, `NTE_INVALID_PARAMETER`, `STATUS_LONGJUMP`
```cpp
HANDLE phEventVal{};
const auto res = CbNt::Layers::NCrypt::InvokeNCryptNotifyChangeKey(0ULL, &phEventVal, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptOpenKey`

**Kind:** `Function` | **Ordinal:** `90` | **RVA:** `0x9320` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncrypt/nf-ncrypt-ncryptopenkey)

The NCryptOpenKey function opens a key that exists in the specified CNG key storage provider.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0x40`; Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ncrypt!DebugTraceError`, `ncrypt!WPP_SF_sDsd`, `ncrypt!DereferenceProvider`, `ncrypt!NormalizeNteStatus`, `ncrypt!SafeAllocaAllocateFromHeap`, `ntdll!memset`, `ntdll!memmove`, `ncrypt!WPP_SF_PSDD`, `ncrypt!EtwLogNCryptOpenKeyFailed`, `ncrypt!MSCryptFree`
- **Callers (218 across corpus):** `aadcloudap!CacheNGCPinAndGetCertificate`, `aadcloudap!TokenBindingHelper::DeleteBindingKey`, `aadcloudap!TokenBindingHelper::InitializeBindingKey`, `aadcloudap!CertificatePrivateKeyHelper::Open`, `aadtb!PrivateKeyNGC::Open`, `aadwamextension!OpenBindingKey`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptOpenKey(std::uintptr_t hProvider, std::uintptr_t* phKey, const wchar_t* pszKeyName, std::uint32_t dwLegacyKeySpec, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hProvider` | `std::uintptr_t` | `in` | `8/4B` | The handle of the key storage provider to open the key from. |
| 1 | `phKey` | `std::uintptr_t*` | `out` | `8/4B` | A pointer to a NCRYPT_KEY_HANDLE variable that receives the key handle. When you have finished using this handle, release it by passing it to the NCryptFreeObject function. |
| 2 | `pszKeyName` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that contains the name of the key to retrieve. |
| 3 | `dwLegacyKeySpec` | `std::uint32_t` | `in` | `4/4B` | A legacy identifier that specifies the type of key. This can be one of the following values. |
| 4 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Flags that modify function behavior. This can be zero or a combination of one or more of the following values. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `NTE_BAD_FLAGS`, `NTE_BAD_KEYSET`, `NTE_INVALID_HANDLE`, `NTE_INVALID_PARAMETER`, `NTE_NO_MEMORY`, `STATUS_INTEGER_OVERFLOW`, `STATUS_CANNOT_GRANT_REQUESTED_OPLOCK`, `STATUS_NO_DATA_DETECTED`, `STATUS_DEVICE_PAPER_EMPTY`, `STATUS_LONGJUMP`, `STATUS_WAIT_2`
```cpp
std::uintptr_t phKeyVal{};
const auto res = CbNt::Layers::NCrypt::InvokeNCryptOpenKey(0ULL, &phKeyVal, L"", 0U, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptOpenKeyProtector`

**Kind:** `Function` | **Ordinal:** `91` | **RVA:** `0x17ED0` | **CC:** `stdcall` | **x86 stack:** `12B`

Opens a handle or reference to key protector within the CNG key storage; delegates to `ncrypt!Feature_1025999162__private_IsEnabledDeviceUsageNoInline`, `ncrypt!DebugTraceError`, `bcrypt!BCryptResolveProviders`, `ncrypt!SafeAllocaAllocateFromHeap`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Consults Windows feature-staging gate (`Feature_*` / WIL); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!memset`, `ncrypt!WPP_SF_qSD`, `ncrypt!Feature_1025999162__private_IsEnabledDeviceUsageNoInline`, `ncrypt!DebugTraceError`, `bcrypt!BCryptResolveProviders`, `ncrypt!SafeAllocaAllocateFromHeap`, `ntdll!memmove`, `ncrypt!LoadProviderEx`, `ncrypt!NCryptCloseKeyProtector`, `bcrypt!BCryptFreeBuffer`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `ncrypt!CNG_OpenProtectionDescriptor`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptOpenKeyProtector(void* context, const wchar_t* pszFunction, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 1 | `pszFunction` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying function. |
| 2 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_INVALID_PARAMETER`, `NTE_INVALID_HANDLE`, `STATUS_WAIT_2`, `STATUS_INVALID_HANDLE`, `STATUS_DEVICE_PAPER_EMPTY`, `STATUS_REPARSE_GLOBAL`, `STATUS_ABANDONED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_NO_MEMORY`, `STATUS_INTERNAL_ERROR`, `STATUS_BUFFER_OVERFLOW`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeNCryptOpenKeyProtector(nullptr, L"", 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptOpenStorageProvider`

**Kind:** `Function` | **Ordinal:** `92` | **RVA:** `0x63C0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncrypt/nf-ncrypt-ncryptopenstorageprovider)

The NCryptOpenStorageProvider function loads and initializes a CNG key storage provider.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptResolveProviders`, `ncrypt!WPP_SF_sDsd`, `bcrypt!BCryptFreeBuffer`, `ncrypt!NormalizeNteStatus`, `ncrypt!SafeAllocaAllocateFromHeap`, `ntdll!memset`, `ntdll!memmove`, `ncrypt!LoadProviderEx`, `ncrypt!I_GetProcessName`, `ncrypt!McTemplateU0zdz_EventWriteTransfer`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (339 across corpus):** `aadcloudap!CacheNGCPinAndGetCertificate`, `aadcloudap!CertificatePrivateKeyHelper::CreateNew`, `aadcloudap!TokenBindingHelper::DeleteBindingKey`, `aadcloudap!TokenBindingHelper::InitializeBindingKey`, `aadcloudap!TokenBindingHelper::IsKeyGuardWithAttestationAvailab`, `aadcloudap!CertificatePrivateKeyHelper::Open`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptOpenStorageProvider(std::uintptr_t* phProvider, const wchar_t* pszProviderName, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `phProvider` | `std::uintptr_t*` | `out` | `8/4B` | A pointer to a NCRYPT_PROV_HANDLE variable that receives the provider handle. When you have finished using this handle, release it by passing it to the NCryptFreeObject function. |
| 1 | `pszProviderName` | `const wchar_t*` | `in, opt` | `8/4B` | A pointer to a null-terminated Unicode string that identifies the key storage provider to load. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Flags that modify the behavior of the function. No flags are defined for this function. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `NTE_BAD_FLAGS`, `NTE_INVALID_PARAMETER`, `NTE_NO_MEMORY`, `STATUS_WAIT_2`, `STATUS_INTEGER_OVERFLOW`, `STATUS_DEVICE_PAPER_EMPTY`, `STATUS_REPARSE_GLOBAL`, `STATUS_ABANDONED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_NO_MEMORY`, `STATUS_INTERNAL_ERROR`, `STATUS_BUFFER_OVERFLOW`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`
```cpp
std::uintptr_t phProviderVal{};
const auto res = CbNt::Layers::NCrypt::InvokeNCryptOpenStorageProvider(&phProviderVal, L"", 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptProtectKey`

**Kind:** `Function` | **Ordinal:** `93` | **RVA:** `0x13A00` | **CC:** `stdcall` | **x86 stack:** `32B`

Changes protection for key within the CNG key storage; delegates to `ncrypt!EtwLogNCryptProtectKeyFailed`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ncrypt!WPP_SF_qD`, `ncrypt!WPP_SF_sDsd`, `ncrypt!EtwLogNCryptProtectKeyFailed`
- **Callers (2 across corpus):** `ncrypt!I_AddRecipientsAndEncodeMessage`, `ncrypt!I_CreateAndCombinerRecipient`
- **Signature:** `std::uint32_t CBNT_WINAPI NCryptProtectKey(std::uintptr_t contextValue, const wchar_t** outWideText, std::uint8_t* outputBytes, std::uint32_t flags, void* pMemPara, HWND hWnd, std::uintptr_t contextValue2, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 1 | `outWideText` | `const wchar_t**` | `out` | `8/4B` | Address of a pointer variable (`const wchar_t**`) that receives the returned out wide text. |
| 2 | `outputBytes` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output bytes on output. |
| 3 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 4 | `pMemPara` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing mem para storage. |
| 5 | `hWnd` | `HWND` | `in` | `8/4B` | Handle (`HWND`) identifying the target wnd. |
| 6 | `contextValue2` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value2. |
| 7 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `NTE_INVALID_HANDLE`
```cpp
const wchar_t* outWideTextOut = nullptr;
const auto res = CbNt::Layers::NCrypt::InvokeNCryptProtectKey(0ULL, &outWideTextOut, nullptr, 0U, nullptr, nullptr, 0ULL, 0U);
if (res.has_value()) { /* consume *res */ }
```

### `ncrypt!NCryptProtectSecret`

**Kind:** `Function` | **Ordinal:** `94` | **RVA:** `0xC880` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncryptprotect/nf-ncryptprotect-ncryptprotectsecret)

The NCryptProtectSecret function encrypts data to a specified protection descriptor. Call NCryptUnprotectSecret to decrypt the data.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!memset`, `ncrypt!KeyProtRouter_GetSettings`, `ncrypt!CNG_FindBCryptOidInfo`, `ncrypt!WPP_SF_sDsd`, `ncrypt!VerifyStackAvailable`, `bcrypt!BCryptGenRandom`, `ncrypt!CMSG_InitEnveloped`, `ncrypt!I_CMsgFree`, `ncrypt!I_AddRecipientsAndEncodeMessage`, `ncrypt!NCryptMsgClose`
- **Syscall Reach:** `NtReleaseSemaphore`, `NtRaiseException`
- **Callers (12 across corpus):** `crypt32!PfxProtectPassword`, `cryptowinrt!Windows::Security::Cryptography::Core::CDataProtecti`, `efscore!EfsxStreamDpapiNgProtectorDataCreate`, `efscore!PFileWrapInRMSLicense`, `efscore!CDplProtectorTest::Protect`, `efscore!CDplAccount::Serialize`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptProtectSecret(void* hDescriptor, std::uint32_t dwFlags, const std::uint8_t* pbData, std::uint32_t cbData, const void* pMemPara, HWND hWnd, std::uint8_t** ppbProtectedBlob, std::uint32_t* pcbProtectedBlob)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hDescriptor` | `void*` | `in` | `8/4B` | Handle of the protection descriptor object. Create the handle by calling NCryptCreateProtectionDescriptor . |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | The flag can be zero or the following value. |
| 2 | `pbData` | `const std::uint8_t*` | `in` | `8/4B` | Pointer to the byte array to be protected. |
| 3 | `cbData` | `std::uint32_t` | `in` | `4/4B` | Number of bytes in the binary array specified by the pbData parameter. |
| 4 | `pMemPara` | `const void*` | `in, opt` | `8/4B` | Pointer to an NCRYPT_ALLOC_PARA structure that you can use to specify custom memory management functions. |
| 5 | `hWnd` | `HWND` | `in, opt` | `8/4B` | Handle to the parent window of the user interface, if any, to be displayed. |
| 6 | `ppbProtectedBlob` | `void**` | `out` | `8/4B` | Address of a variable that receives a pointer to the encrypted data. |
| 7 | `pcbProtectedBlob` | `std::uint32_t*` | `out` | `8/4B` | Pointer to a ULONG variable that contains the size, in bytes, of the encrypted data pointed to by the ppbProtectedBlob variable. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `NTE_INVALID_PARAMETER`, `NTE_NO_MEMORY`, `NTE_INVALID_HANDLE`, `NTE_BAD_FLAGS`, `NTE_NOT_SUPPORTED`, `STATUS_WAIT_2`, `STATUS_DEVICE_PAPER_EMPTY`, `STATUS_INVALID_PARAMETER`, `STATUS_INVALID_HANDLE`, `STATUS_SUCCESS`, `STATUS_SEMAPHORE_LIMIT_EXCEEDED`
```cpp
void* ppbProtectedBlobOut = nullptr;
std::uint32_t pcbProtectedBlobVal{};
const auto res = CbNt::Layers::NCrypt::InvokeNCryptProtectSecret(void* hDescriptor, std::uint32_t dwFlags, const std::uint8_t* pbData, std::uint32_t cbData, const void* pMemPara, HWND hWnd, std::uint8_t** ppbProtectedBlob, std::uint32_t* pcbProtectedBlob);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptQueryProtectionDescriptorName`

**Kind:** `Function` | **Ordinal:** `95` | **RVA:** `0x1C0D0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncryptprotect/nf-ncryptprotect-ncryptqueryprotectiondescriptorname)

The NCryptQueryProtectionDescriptorName function retrieves the protection descriptor rule string associated with a registered descriptor display name.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0xFFFFFFDF`, `dwFlags & 0x20`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `kernelbase!RegOpenKeyExW`, `kernelbase!RegQueryValueExW`, `ncrypt!DebugTraceError`, `kernelbase!RegCloseKey`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Callers (1 across corpus):** `ncrypt!NCryptCreateProtectionDescriptor`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptQueryProtectionDescriptorName(const wchar_t* pwszName, wchar_t* pwszDescriptorString, std::size_t* pcDescriptorString, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pwszName` | `const wchar_t*` | `in` | `8/4B` | The registered display name for the protection descriptor. Register a name by calling the NCryptRegisterProtectionDescriptorName function. |
| 1 | `pwszDescriptorString` | `wchar_t*` | `out` | `8/4B` | A null-terminated Unicode string that contains the protection descriptor rule. Set this value to NULL and set the size of the descriptor string pointed to by pcDescriptorString argument to zero on your initial call to this function. |
| 2 | `pcDescriptorString` | `std::size_t*` | `inout` | `8/4B` | Pointer to a variable that contains the number of characters in the string retrieved in the pwszDescriptorString parameter. Set the variable to zero on your initial call to this function. For more information, see Remarks. |
| 3 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Flag that specifies which registry hive to query for the registered name. This can be zero to look in the HKEY_CURRENT_USER hive or you can specify NCRYPT_MACHINE_KEY_FLAG to query the HKEY_LOCAL_MACHINE hive. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `NTE_INVALID_PARAMETER`, `NTE_BAD_FLAGS`, `ERROR_FILE_NOT_FOUND`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_NOACCESS`, `ERROR_MORE_DATA`, `ERROR_NO_MORE_FILES`, `ERROR_WAKE_SYSTEM_DEBUGGER`, `ERROR_ACCESS_DENIED`, `ERROR_STACK_BUFFER_OVERRUN`, `STATUS_SINGLE_STEP`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_BREAKPOINT`, `STATUS_BUFFER_OVERFLOW`, `STATUS_NO_MORE_FILES`, `STATUS_WAKE_SYSTEM_DEBUGGER`, `STATUS_THREAD_IS_TERMINATING`
```cpp
wchar_t pwszDescriptorStringBuf[64]{};
std::size_t pcDescriptorStringVal{};
const auto res = CbNt::Layers::NCrypt::InvokeNCryptQueryProtectionDescriptorName(L"", pwszDescriptorStringBuf, &pcDescriptorStringVal, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptRegisterProtectionDescriptorName`

**Kind:** `Function` | **Ordinal:** `96` | **RVA:** `0x1C250` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncryptprotect/nf-ncryptprotect-ncryptregisterprotectiondescriptorname)

The NCryptRegisterProtectionDescriptorName function registers the display name and the associated rule string for a protection descriptor.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0xFFFFFFDF`, `dwFlags & 0x20`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `kernelbase!RegCreateKeyExW`, `kernelbase!RegSetValueExW`, `kernelbase!RegDeleteValueW`, `ncrypt!DebugTraceError`, `kernelbase!RegCloseKey`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtSetInformationThread`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptRegisterProtectionDescriptorName(const wchar_t* pwszName, const wchar_t* pwszDescriptorString, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pwszName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated Unicode string that contains the display name of the descriptor to be registered. |
| 1 | `pwszDescriptorString` | `const wchar_t*` | `in, opt` | `8/4B` | Pointer to a null-terminated Unicode string that contains a protection descriptor rule. If this parameter is NULL or the string is empty, the registry value previously created for the pwszName parameter will be deleted. |
| 2 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A constant that indicates the registry hive under which to register the new entry. If this value is zero (0), the registry root is HKEY_CURRENT_USER . If this value is NCRYPT_MACHINE_KEY_FLAG , the root is HKEY_LOCAL_MACHINE . |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `NTE_INVALID_PARAMETER`, `NTE_BAD_FLAGS`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_PARAMETER`, `ERROR_BADKEY`, `ERROR_NOACCESS`, `ERROR_MORE_DATA`, `ERROR_NO_MORE_FILES`, `ERROR_WAKE_SYSTEM_DEBUGGER`, `ERROR_ACCESS_DENIED`, `ERROR_FILE_NOT_FOUND`, `STATUS_SINGLE_STEP`, `STATUS_GUARD_PAGE_VIOLATION`, `STATUS_DATATYPE_MISALIGNMENT`, `STATUS_BREAKPOINT`, `STATUS_BUFFER_OVERFLOW`, `STATUS_NO_MORE_FILES`, `STATUS_WAKE_SYSTEM_DEBUGGER`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeNCryptRegisterProtectionDescriptorName(L"", L"", 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptSecretAgreement`

**Kind:** `Function` | **Ordinal:** `97` | **RVA:** `0x5A40` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncrypt/nf-ncrypt-ncryptsecretagreement)

The NCryptSecretAgreement function creates a secret agreement value from a private and a public key.

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`); Checks flag/bitmask branch(es): `dwFlags & 0x40`; Dynamically allocates temporary or output heap memory.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ntdll!RtlAllocateHeap`, `ncrypt!NormalizeNteStatus`, `ncrypt!WPP_SF_sDsd`, `ncrypt!I_GetProcessName`, `ncrypt!McTemplateU0qzzzzdz_EventWriteTransfer`, `ncrypt!MSCryptFree`, `ncrypt!WPP_SF_PPD`, `ncrypt!CertInUseLog`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (12 across corpus):** `certcli!microsoft::fs::cryptography::CngNCryptCipher::Genera`, `certenroll!microsoft::fs::cryptography::CngNCryptCipher::Genera`, `cloudap!KerbGetSharedECDHKeyNCrypt`, `crypt32!ICM_CNGDefaultImportKeyAgree`, `efscore!EfsDeriveKeyInKsp`, `fveapi!CFveApiBase::DecryptIntermediateKeySecretAgreement`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptSecretAgreement(std::uintptr_t hPrivKey, std::uintptr_t hPubKey, std::uintptr_t* phAgreedSecret, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hPrivKey` | `std::uintptr_t` | `in` | `8/4B` | The handle of the private key to use to create the secret agreement value. This key and the hPubKey key must come from the same key storage provider. |
| 1 | `hPubKey` | `std::uintptr_t` | `in` | `8/4B` | The handle of the public key to use to create the secret agreement value. This key and the hPrivKey key must come from the same key storage provider. |
| 2 | `phAgreedSecret` | `std::uintptr_t*` | `out` | `8/4B` | A pointer to an NCRYPT_SECRET_HANDLE variable that receives a handle that represents the secret agreement value. When this handle is no longer needed, release it by passing it to the NCryptFreeObject function. |
| 3 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Flags that modify function behavior. This can be zero or a combination of one or more of the following values. The set of valid flags is specific to each key storage provider. The following flag applies to all providers. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `NTE_INVALID_HANDLE`, `NTE_INVALID_PARAMETER`, `NTE_NO_MEMORY`, `NTE_SILENT_CONTEXT`, `STATUS_LONGJUMP`, `STATUS_CANNOT_GRANT_REQUESTED_OPLOCK`, `STATUS_NO_DATA_DETECTED`, `STATUS_DEVICE_PAPER_EMPTY`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uintptr_t phAgreedSecretVal{};
const auto res = CbNt::Layers::NCrypt::InvokeNCryptSecretAgreement(0ULL, 0ULL, &phAgreedSecretVal, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptSetAuditingInterface`

**Kind:** `Function` | **Ordinal:** `98` | **RVA:** `0x1A920` | **CC:** `stdcall` | **x86 stack:** `4B`

Updates or configures auditing interface within the CNG key storage; delegates to `kernel32!GetCurrentProcess`, `kernelbase!OpenProcessToken`, `kernelbase!GetLastError`, `ncrypt!DebugTraceError`; reaches syscall(s) `NtOpenProcessToken`, `NtPrivilegeCheck`, `NtAllocateVirtualMemory`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `kernel32!GetCurrentProcess`, `kernelbase!OpenProcessToken`, `kernelbase!GetLastError`, `ncrypt!DebugTraceError`, `kernelbase!PrivilegeCheck`, `kernelbase!CloseHandle`
- **Syscall Reach:** `NtOpenProcessToken`, `NtPrivilegeCheck`, `NtAllocateVirtualMemory`, `NtClose`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetEvent`, `NtTraceControl`
- **Signature:** `std::uint32_t CBNT_WINAPI NCryptSetAuditingInterface(const void* auditingInterface)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `auditingInterface` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying auditing interface input data. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_INVALID_HANDLE`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_NOT_ENOUGH_QUOTA`, `ERROR_GEN_FAILURE`, `ERROR_BAD_IMPERSONATION_LEVEL`, `ERROR_NOACCESS`, `ERROR_INVALID_PARAMETER`, `ERROR_STACK_BUFFER_OVERRUN`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_INVALID_HANDLE`, `STATUS_OBJECT_TYPE_MISMATCH`, `STATUS_QUOTA_EXCEEDED`, `STATUS_UNSUCCESSFUL`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeNCryptSetAuditingInterface(nullptr);
if (res.has_value()) { /* consume *res */ }
```

### `ncrypt!NCryptSetProperty`

**Kind:** `Function` | **Ordinal:** `99` | **RVA:** `0x17300` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncrypt/nf-ncrypt-ncryptsetproperty)

The NCryptSetProperty function sets the value for a named property for a CNG key storage object.

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`); Checks flag/bitmask branch(es): `dwFlags & 0x40`.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ncrypt!WPP_SF_PSD`, `ncrypt!WPP_SF_sDsd`, `kernelbase!LocalFree`, `ntdll!RtlFreeHeap`, `ncrypt!DereferenceProvider`, `ncrypt!NormalizeNteStatus`, `kernelbase!IsValidSecurityDescriptor`, `ntdll!memcmp`, `sechost!ConvertSecurityDescriptorToStringSecurityDescriptorW`, `kernelbase!GetLastError`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (240 across corpus):** `aadcloudap!CacheNGCPinAndGetCertificate`, `aadcloudap!CertificatePrivateKeyHelper::CreateKey`, `aadcloudap!CertificatePrivateKeyHelper::CreateNew`, `aadcloudap!TokenBindingHelper::DeleteBindingKey`, `aadcloudap!TokenBindingHelper::InitializeBindingKey`, `aadcloudap!TokenBindingHelper::IsKeyGuardWithAttestationAvailab`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptSetProperty(std::uintptr_t hObject, const wchar_t* pszProperty, std::uint8_t* pbInput, std::uint32_t cbInput, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hObject` | `std::uintptr_t` | `in` | `8/4B` | The handle of the key storage object to set the property for. |
| 1 | `pszProperty` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that contains the name of the property to set. This can be one of the predefined Key Storage Property Identifiers or a custom property identifier. |
| 2 | `pbInput` | `std::uint8_t*` | `in` | `8/4B` | The address of a buffer that contains the new property value. The cbInput parameter contains the size of this buffer. |
| 3 | `cbInput` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the pbInput buffer. |
| 4 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Flags that modify function behavior. This can be zero or a combination of one or more of the following values. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `NTE_BAD_FLAGS`, `NTE_INVALID_HANDLE`, `NTE_INVALID_PARAMETER`, `NTE_NO_MEMORY`, `NTE_NOT_SUPPORTED`, `NTE_BAD_DATA`, `NTE_SILENT_CONTEXT`, `ERROR_INVALID_HANDLE`, `ERROR_INVALID_SECURITY_DESCR`, `ERROR_INVALID_PARAMETER`, `ERROR_UNKNOWN_REVISION`, `ERROR_NONE_MAPPED`, `ERROR_INVALID_ACL`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_BAD_DESCRIPTOR_FORMAT`, `STATUS_LONGJUMP`, `STATUS_WAIT_2`, `STATUS_DEVICE_PAPER_EMPTY`, `STATUS_CANNOT_GRANT_REQUESTED_OPLOCK`, `STATUS_NO_DATA_DETECTED`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeNCryptSetProperty(0ULL, L"", nullptr, 0U, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptSignHash`

**Kind:** `Function` | **Ordinal:** `100` | **RVA:** `0x5DD0` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncrypt/nf-ncrypt-ncryptsignhash)

The NCryptSignHash function creates a signature over data to be signed.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0x40`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ncrypt!NormalizeNteStatus`, `ncrypt!WPP_SF_sDsd`, `ncrypt!I_GetProcessName`, `ncrypt!McTemplateU0qzzzzdz_EventWriteTransfer`, `ncrypt!CertInUseLog`, `ncrypt!WPP_SF_PD`
- **Callers (51 across corpus):** `aadcloudap!CryptoHelper::SignData`, `aadcloudap!CryptoHelper::SignDataWithCert`, `aadtb!CertificateWin32::Sign`, `aadwamextension!CryptoHelper::SignData`, `certcli!fsNCryptSignHash`, `certenroll!fsNCryptSignHash`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptSignHash(std::uintptr_t hKey, void* pPaddingInfo, std::uint8_t* pbHashValue, std::uint32_t cbHashValue, std::uint8_t* pbSignature, std::uint32_t cbSignature, std::uint32_t* pcbResult, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hKey` | `std::uintptr_t` | `in` | `8/4B` | The handle of the private key to use to generate the signature. |
| 1 | `pPaddingInfo` | `void*` | `in, opt` | `8/4B` | A pointer to a structure that contains padding information. The actual type of structure this parameter points to depends on the value of the *dwFlags* parameter. When *dwFlags* is 0, this parameter must be NULL. |
| 2 | `pbHashValue` | `std::uint8_t*` | `in` | `8/4B` | A pointer to a buffer that contains the input to be signed. The *cbHashValue* parameter contains the size of this buffer. |
| 3 | `cbHashValue` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the *pbHashValue* buffer. |
| 4 | `pbSignature` | `std::uint8_t*` | `out` | `8/4B` | The address of a buffer to receive the signature produced by this function. The *cbSignature* parameter contains the size of this buffer. |
| 5 | `cbSignature` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the *pbSignature* buffer. This parameter is ignored if the *pbSignature* parameter is NULL. |
| 6 | `pcbResult` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a DWORD variable that receives the number of bytes copied to the *pbSignature* buffer. If *pbSignature* is NULL, this receives the size, in bytes, required for the signature. |
| 7 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. The allowed set of flags depends on the type of key specified by the *hKey* parameter. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following: | Return code | Description | |-------------|-------------| | ERROR_SUCCESS | The function was successful.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `NTE_BAD_ALGID`, `NTE_BAD_FLAGS`, `NTE_INVALID_HANDLE`, `NTE_INVALID_PARAMETER`, `NTE_NO_MEMORY`, `NTE_SILENT_CONTEXT`, `STATUS_CANNOT_GRANT_REQUESTED_OPLOCK`, `STATUS_NO_DATA_DETECTED`, `STATUS_LONGJUMP`
```cpp
std::uint32_t pcbResultVal{};
const auto res = CbNt::Layers::NCrypt::InvokeNCryptSignHash(0ULL, nullptr, nullptr, 0U, nullptr, 0U, &pcbResultVal, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptStreamClose`

**Kind:** `Function` | **Ordinal:** `101` | **RVA:** `0x15760` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncryptprotect/nf-ncryptprotect-ncryptstreamclose)

The NCryptStreamClose function closes a data protection stream object opened by using the NCryptStreamOpenToProtect or NCryptStreamOpenToUnprotect functions.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ncrypt!WPP_SF_sDsd`, `ncrypt!I_StreamFree`
- **Callers (7 across corpus):** `cryptowinrt!Windows::Security::Cryptography::Core::CDataProtecti`, `efswrt!I_StreamClose`, `efswrt!I_StreamCloseEx`, `laps!EncryptOrDecrypt`, `roamingsecurity!sub_180001590`, `xblauthmanager!ReadEncryptedFile`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptStreamClose(void* hStream)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hStream` | `void*` | `in` | `8/4B` | Data stream handle returned by NCryptStreamOpenToProtect or NCryptStreamOpenToUnprotect . |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `NTE_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeNCryptStreamClose(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptStreamOpenToProtect`

**Kind:** `Function` | **Ordinal:** `102` | **RVA:** `0xECF0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncryptprotect/nf-ncryptprotect-ncryptstreamopentoprotect)

The NCryptStreamOpenToProtect function opens a stream object that can be used to encrypt large amounts of data to a given protection descriptor. Call NCryptStreamUpdate to encrypt the content. To encrypt smaller messages such as keys and passwords, call NCryptProtectSecret .

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0xDFFFFF3F`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!memset`, `ncrypt!KeyProtRouter_GetSettings`, `ncrypt!CNG_FindBCryptOidInfo`, `ncrypt!I_DefaultExtrenalAlloc`, `bcrypt!BCryptGenRandom`, `ncrypt!NCryptMsgCreate`, `ncrypt!I_AddRecipientsAndEncodeMessage`, `ncrypt!WPP_SF_sDsd`, `kernelbase!LocalFree`, `ncrypt!DebugTraceError`
- **Syscall Reach:** `NtReleaseSemaphore`, `NtRaiseException`, `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`
- **Callers (5 across corpus):** `cryptowinrt!Windows::Security::Cryptography::Core::CDataProtecti`, `efswrt!I_StreamOpenToProtectToIdentity`, `laps!EncryptOrDecrypt`, `roamingsecurity!sub_180001590`, `xblauthmanager!WriteEncryptedFile`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptStreamOpenToProtect(void* hDescriptor, std::uint32_t dwFlags, HWND hWnd, void* pStreamInfo, void* phStream)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hDescriptor` | `void*` | `in` | `8/4B` | Handle of the protection descriptor. Create the handle by calling NCryptCreateProtectionDescriptor . |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | The flag can be zero or the following value. |
| 2 | `hWnd` | `HWND` | `in, opt` | `8/4B` | Handle to the parent window of the user interface, if any, to be displayed. |
| 3 | `pStreamInfo` | `void*` | `in` | `8/4B` | Pointer to an NCRYPT_PROTECT_STREAM_INFO structure that contains the address of a user defined callback function to receive the encrypted data and a pointer to user-defined context data. |
| 4 | `phStream` | `void*` | `out` | `8/4B` | Pointer to the stream object handle. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `NTE_BAD_FLAGS`, `NTE_INVALID_HANDLE`, `NTE_INVALID_PARAMETER`, `NTE_NO_MEMORY`, `ERROR_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_INVALID_HANDLE`, `STATUS_SUCCESS`, `STATUS_SEMAPHORE_LIMIT_EXCEEDED`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeNCryptStreamOpenToProtect(nullptr, 0U, nullptr, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptStreamOpenToUnprotect`

**Kind:** `Function` | **Ordinal:** `103` | **RVA:** `0xFDC0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncryptprotect/nf-ncryptprotect-ncryptstreamopentounprotect)

The NCryptStreamOpenToUnprotect function opens a stream object that can be used to decrypt large amounts of data to the same protection descriptor used for encryption. Call NCryptStreamUpdate to perform the decryption. To decrypt smaller messages such as keys and passwords, call NCryptUnprotectSecret .

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0xDFFFFF3F`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ncrypt!DebugTraceError`, `ncrypt!I_StreamOpenToUnprotect`, `ncrypt!WPP_SF_sDsd`, `ncrypt!I_StreamFree`
- **Callers (5 across corpus):** `cryptowinrt!Windows::Security::Cryptography::Core::CDataProtecti`, `efswrt!I_StreamOpenToUnprotect`, `laps!EncryptOrDecrypt`, `roamingsecurity!sub_180001590`, `xblauthmanager!ReadEncryptedFile`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptStreamOpenToUnprotect(void* pStreamInfo, std::uint32_t dwFlags, HWND hWnd, void* phStream)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStreamInfo` | `void*` | `in` | `8/4B` | Pointer to an NCRYPT_PROTECT_STREAM_INFO structure that contains the address of a user defined callback function to receive the decrypted data and a pointer to user-defined context data. |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A flag that specifies additional information for the key service provider. This can be zero or the following value. |
| 2 | `hWnd` | `HWND` | `in, opt` | `8/4B` | Handle to the parent window of the user interface, if any, to be displayed. |
| 3 | `phStream` | `void*` | `out` | `8/4B` | Pointer to the handle of the decrypted stream of data. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `NTE_BAD_FLAGS`, `NTE_INVALID_PARAMETER`, `NTE_NO_MEMORY`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeNCryptStreamOpenToUnprotect(nullptr, 0U, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptStreamOpenToUnprotectEx`

**Kind:** `Function` | **Ordinal:** `104` | **RVA:** `0x1C400` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncryptprotect/nf-ncryptprotect-ncryptstreamopentounprotectex)

Opens a stream object that can be used to decrypt large amounts of data to the same protection descriptor used for encryption.Call NCryptStreamUpdate to perform the decryption. To decrypt smaller messages such as keys and passwords, call NCryptUnprotectSecret .

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0xFFFFFF3E`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ncrypt!DebugTraceError`, `ncrypt!I_StreamOpenToUnprotect`, `ncrypt!I_StreamFree`
- **Callers (1 across corpus):** `efswrt!I_StreamOpenToUnprotectEx`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptStreamOpenToUnprotectEx(void* pStreamInfo, std::uint32_t dwFlags, HWND hWnd, void* phStream)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pStreamInfo` | `void*` | `in` | `8/4B` | A pointer to NCRYPT_PROTECT_STREAM_INFO_EX. |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Only the NCRYPT_SILENT_FLAG is supported. |
| 2 | `hWnd` | `HWND` | `in, opt` | `8/4B` | A window handle to be used as the parent of any user interface that is displayed. |
| 3 | `phStream` | `void*` | `out` | `8/4B` | Receives a pointer to a stream handle. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to: ERROR_SUCCESS NTE_INVALID_PARAMETER NTE_BAD_FLAGS NTE_BAD_DATA NTE_NO_MEMORY NTE_NOT_FOUND NTE_NOT_SUPPORTED NTE_INVALID_HANDLE NTE_BAD_KEY NTE_BAD_PROVIDER...
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `NTE_INVALID_PARAMETER`, `NTE_BAD_FLAGS`, `NTE_BAD_DATA`, `NTE_NO_MEMORY`, `NTE_NOT_FOUND`, `NTE_NOT_SUPPORTED`, `NTE_INVALID_HANDLE`, `NTE_BAD_KEY`, `NTE_BAD_PROVIDER`, `NTE_BAD_TYPE`, `NTE_DECRYPTION_FAILURE`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeNCryptStreamOpenToUnprotectEx(nullptr, 0U, nullptr, nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptStreamUpdate`

**Kind:** `Function` | **Ordinal:** `105` | **RVA:** `0xF0E0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncryptprotect/nf-ncryptprotect-ncryptstreamupdate)

The NCryptStreamUpdate function encrypts and decrypts blocks of data.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntasn1!ASN1DER_DecTagLength`, `ncrypt!I_DefaultExtrenalAlloc`, `ntdll!memmove`, `ntdll!memset`, `ncrypt!I_StreamOpenProtectedMessage`, `ncrypt!WPP_SF_sDsd`, `ncrypt!CMSG_UpdateStream`, `ncrypt!DebugTraceError`, `ncrypt!CMSG_ImportContentEncryptionKey`
- **Callers (7 across corpus):** `cryptowinrt!Windows::Security::Cryptography::Core::CDataProtecti`, `efswrt!I_StreamDoProtectOrUnprotectWork`, `efswrt!I_StreamUpdate`, `laps!EncryptOrDecrypt`, `roamingsecurity!sub_180002140`, `xblauthmanager!ReadEncryptedFile`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptStreamUpdate(void* hStream, const std::uint8_t* pbData, std::size_t cbData, std::int32_t fFinal)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hStream` | `void*` | `in` | `8/4B` | Handle to the stream object created by calling NCryptStreamOpenToProtect or NCryptStreamOpenToUnprotect . |
| 1 | `pbData` | `const std::uint8_t*` | `in` | `8/4B` | Pointer to the byte array to be processed. |
| 2 | `cbData` | `std::size_t` | `in` | `8/4B` | Number of bytes in the binary array specified by the pbData parameter. |
| 3 | `fFinal` | `std::int32_t` | `in` | `4/4B` | A Boolean value that specifies whether the last block of data has been processed. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `NTE_BAD_DATA`, `NTE_INVALID_HANDLE`, `NTE_NO_MEMORY`, `STATUS_LONGJUMP`, `STATUS_INTEGER_OVERFLOW`, `STATUS_DEVICE_PAPER_EMPTY`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeNCryptStreamUpdate(nullptr, nullptr, 0ULL, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptTranslateHandle`

**Kind:** `Function` | **Ordinal:** `106` | **RVA:** `0x11B0` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncrypt/nf-ncrypt-ncrypttranslatehandle)

The NCryptTranslateHandle function translates a CryptoAPI handle into a CNG key handle.

- **Internal Behavior / Modes:** Performs multi-byte / UTF-16 character encoding conversion; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `cryptsp!CryptGetProvParam`, `ncrypt!DebugTraceError`, `ncrypt!WPP_SF_PDD`, `ncrypt!WPP_SF_sDsd`, `kernelbase!MultiByteToWideChar`, `kernelbase!GetLastError`, `ncrypt!NormalizeNteStatus`, `ncrypt!NCryptOpenKey`, `ncrypt!NCryptFreeObject`, `ncrypt!NCryptOpenStorageProvider`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtQueryVirtualMemory`, `NtSetInformationThread`, `NtTerminateProcess`, `NtWaitForAlertByThreadId`, `NtRaiseException`, `NtContinue`, `NtContinueEx`
- **Callers (5 across corpus):** `crypt32!ICM_FillSignerEncryptedDigest`, `crypt32!ICM_ImportContentEncryptKey`, `crypt32!ICM_LengthEncryptedDigestAndAlgorithm`, `crypt32!CryptSignCertificate`, `cryptxml!CryptXmlCNGSign`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptTranslateHandle(std::uintptr_t* phProvider, std::uintptr_t* phKey, std::uintptr_t hLegacyProv, std::uintptr_t hLegacyKey, std::uint32_t dwLegacyKeySpec, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `phProvider` | `std::uintptr_t*` | `out, opt` | `8/4B` | A pointer to an NCRYPT_PROV_HANDLE variable that receives the handle of the CNG key storage provider that owns the CNG key placed in the phKey parameter. This parameter can be NULL if this handle is not needed. |
| 1 | `phKey` | `std::uintptr_t*` | `out` | `8/4B` | A pointer to a NCRYPT_KEY_HANDLE variable that receives the CNG key handle. |
| 2 | `hLegacyProv` | `std::uintptr_t` | `in` | `8/4B` | The handle of the CryptoAPI provider that contains the key to translate. This function will translate the CryptoAPI key that is in the container in this provider. |
| 3 | `hLegacyKey` | `std::uintptr_t` | `in, opt` | `8/4B` | The handle of a CryptoAPI key to use to help determine the key specification for the returned key. |
| 4 | `dwLegacyKeySpec` | `std::uint32_t` | `in, opt` | `4/4B` | Specifies the key specification for the key. This can be one of the following values. If hLegacyKey is NULL and dwLegacyKeySpec is zero, this function will attempt to determine the key specification from the hLegacyProv handle. |
| 5 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. No flags are defined for this function. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `NTE_BAD_FLAGS`, `NTE_INVALID_PARAMETER`, `NTE_NO_MEMORY`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_FLAGS`, `ERROR_INVALID_PARAMETER`, `ERROR_NO_UNICODE_TRANSLATION`, `ERROR_BAD_LENGTH`, `ERROR_ACCESS_DENIED`, `ERROR_NOT_SUPPORTED`, `ERROR_OBJECT_NAME_EXISTS`, `STATUS_WAIT_2`, `STATUS_OPLOCK_HANDLE_CLOSED`, `STATUS_DEVICE_PAPER_EMPTY`, `STATUS_INVALID_PARAMETER_4`, `STATUS_INVALID_PARAMETER`, `STATUS_SOME_NOT_MAPPED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_SUCCESS`, `STATUS_STACK_BUFFER_OVERRUN`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`
```cpp
std::uintptr_t phProviderVal{};
std::uintptr_t phKeyVal{};
const auto res = CbNt::Layers::NCrypt::InvokeNCryptTranslateHandle(&phProviderVal, &phKeyVal, 0ULL, 0ULL, 0U, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptUnprotectKey`

**Kind:** `Function` | **Ordinal:** `107` | **RVA:** `0x13BA0` | **CC:** `stdcall` | **x86 stack:** `28B`

Removes protection from key within the CNG key storage; delegates to `ncrypt!DebugTraceError`, `ncrypt!EtwLogNCryptUnprotectKeyFailed`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ncrypt!WPP_SF_qD`, `ncrypt!WPP_SF_sDsd`, `ncrypt!DebugTraceError`, `ncrypt!EtwLogNCryptUnprotectKeyFailed`
- **Callers (2 across corpus):** `ncrypt!I_GetContentEncryptKey`, `ncrypt!I_UnprotectCombinerRecipientKey`
- **Signature:** `std::uint32_t CBNT_WINAPI NCryptUnprotectKey(std::uintptr_t contextValue, std::uintptr_t contextValue2, void* context, HWND window, std::uintptr_t contextValue3, std::uintptr_t contextValue4, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 1 | `contextValue2` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value2. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 3 | `window` | `HWND` | `in` | `8/4B` | Handle (`HWND`) identifying the target window. |
| 4 | `contextValue3` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value3. |
| 5 | `contextValue4` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value4. |
| 6 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** Returns `std::uint32_t`.
- **Possible Error / Status Codes:** `NTE_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeNCryptUnprotectKey(0ULL, 0ULL, nullptr, nullptr, 0ULL, 0ULL, 0);
if (res.has_value()) { /* consume *res */ }
```

### `ncrypt!NCryptUnprotectSecret`

**Kind:** `Function` | **Ordinal:** `108` | **RVA:** `0xAD40` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncryptprotect/nf-ncryptprotect-ncryptunprotectsecret)

The NCryptUnprotectSecret function decrypts data to a specified protection descriptor. Call NCryptProtectSecret to encrypt the data.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0xFFFFFFBE`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ncrypt!I_OpenProtectedMessage`, `ncrypt!CMSG_ImportContentEncryptionKey`, `ncrypt!CMSG_DecryptAndAllocate`, `ncrypt!NCryptCloseProtectionDescriptor`, `ncrypt!WPP_SF_sDsd`, `ncrypt!I_GetProcessName`, `ncrypt!McTemplateU0ddz_EventWriteTransfer`, `ncrypt!DebugTraceError`
- **Callers (20 across corpus):** `crypt32!PfxGetPassword`, `cryptowinrt!Windows::Security::Cryptography::Core::CDataProtecti`, `cryptuiwizard!sub_180019104`, `efscore!EfsxStreamExtractDpapiNgFileKey`, `efscore!PFileUnwrapRMSLicense`, `efscore!CDplUser::RecoveryIngestionHelper`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptUnprotectSecret(void* phDescriptor, std::uint32_t dwFlags, const std::uint8_t* pbProtectedBlob, std::uint32_t cbProtectedBlob, const void* pMemPara, HWND hWnd, std::uint8_t** ppbData, std::uint32_t* pcbData)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `phDescriptor` | `void*` | `out, opt` | `8/4B` | Pointer to the protection descriptor handle. |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | The flag can be zero or a bitwise OR of the following values. |
| 2 | `pbProtectedBlob` | `const std::uint8_t*` | `in` | `8/4B` | Pointer to an array of bytes that contains the data to decrypt. |
| 3 | `cbProtectedBlob` | `std::uint32_t` | `in` | `4/4B` | The number of bytes in the array pointed to by the pbProtectedBlob parameter. |
| 4 | `pMemPara` | `const void*` | `in, opt` | `8/4B` | Pointer to an NCRYPT_ALLOC_PARA structure that you can use to specify custom memory management functions. |
| 5 | `hWnd` | `HWND` | `in, opt` | `8/4B` | Handle to the parent window of the user interface, if any, to be displayed. |
| 6 | `ppbData` | `void**` | `out` | `8/4B` | Address of a variable that receives a pointer to the decrypted data. |
| 7 | `pcbData` | `std::uint32_t*` | `out` | `8/4B` | Pointer to a ULONG variable that contains the size, in bytes, of the decrypted data pointed to by the ppbData variable. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `NTE_BAD_FLAGS`, `NTE_INVALID_PARAMETER`, `NTE_BAD_DATA`, `S_OK`, `NTE_INVALID_HANDLE`, `STATUS_WAIT_2`, `STATUS_LONGJUMP`
```cpp
void* ppbDataOut = nullptr;
std::uint32_t pcbDataVal{};
const auto res = CbNt::Layers::NCrypt::InvokeNCryptUnprotectSecret(void* phDescriptor, std::uint32_t dwFlags, const std::uint8_t* pbProtectedBlob, std::uint32_t cbProtectedBlob, const void* pMemPara, HWND hWnd, std::uint8_t** ppbData, std::uint32_t* pcbData);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptVerifyClaim`

**Kind:** `Function` | **Ordinal:** `109` | **RVA:** `0x1B140` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncrypt/nf-ncrypt-ncryptverifyclaim)

Verifies a key attestation claim. In `ncrypt.dll`, it accepts 8 parameter(s) (`hSubjectKey`, `hAuthorityKey`, `dwClaimType`, `pParameterList` (+4 more)); delegates to `ncrypt!WPP_SF_PD`, `ncrypt!Feature_Key_Guard_Attestation__private_ReportUsageFallba`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `Feature_Key_Guard_Attestation__private_featureState & 0x10`; Consults Windows feature-staging gate (`Feature_*` / WIL).
- **Direct Callees:** `ncrypt!WPP_SF_PD`, `ncrypt!Feature_Key_Guard_Attestation__private_ReportUsageFallba`, `ncrypt!ValidateClientKeyHandle`, `ntdll!memcmp`, `ncrypt!DebugTraceError`, `ncrypt!EtwLogNCryptOperationFailed`, `ncrypt!NormalizeNteStatus`
- **Callers (2 across corpus):** `ngcsvc!<lambda_9e36726c20e8107a1a88b4e4e56ec3b4>::operator(`, `scksp!KspVerifyClaimInternal`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptVerifyClaim(std::uintptr_t hSubjectKey, std::uintptr_t hAuthorityKey, std::uint32_t dwClaimType, void* pParameterList, std::uint8_t* pbClaimBlob, std::uint32_t cbClaimBlob, void* pOutput, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hSubjectKey` | `std::uintptr_t` | `in` | `8/4B` | The subject key handle for the claim. |
| 1 | `hAuthorityKey` | `std::uintptr_t` | `in, opt` | `8/4B` | The authority key handle to use when verifying the claim. This parameter is optional because the authority key is self-contained for certain claim types. |
| 2 | `dwClaimType` | `std::uint32_t` | `in` | `4/4B` | The type of claim. |
| 3 | `pParameterList` | `void*` | `in, opt` | `8/4B` | An optional parameter list. |
| 4 | `pbClaimBlob` | `std::uint8_t*` | `in` | `8/4B` | The input claim blob. |
| 5 | `cbClaimBlob` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the *pbClaimBlob* buffer. |
| 6 | `pOutput` | `void*` | `out` | `8/4B` | The output blob. |
| 7 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | NCRYPT_VBS_RETURN_CLAIM_DETAILS_FLAG is a new flag to be set during verification of a VBS-generated claim. |

- **Returns:** Returns a status code that indicates the success or failure of the function. The following are some of the error codes that may be returned from the verification API when verifying VBS key protection attestation claims: | Return Code | Meaning | |-------------|---------| | NTE_BAD_TYPE | The claim...
- **Possible Error / Status Codes:** `NTE_BAD_TYPE`, `STATUS_BAD_DATA`, `STATUS_NO_MEMORY`, `STATUS_INVALID_PARAMETER`, `STATUS_FAIL_CHECK`, `NTE_BAD_VER`, `NTE_BAD_FLAGS`, `NTE_INVALID_PARAMETER`, `NTE_NOT_SUPPORTED`, `STATUS_LONGJUMP`, `STATUS_WAIT_2`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeNCryptVerifyClaim(0ULL, 0ULL, 0U, nullptr, nullptr, 0U, nullptr, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!NCryptVerifySignature`

**Kind:** `Function` | **Ordinal:** `110` | **RVA:** `0x10780` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/ncrypt/nf-ncrypt-ncryptverifysignature)

The NCryptVerifySignature function verifies that the specified signature matches the specified data.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `dwFlags & 0x40`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ncrypt!WPP_SF_PD`, `ncrypt!ValidateClientKeyHandle`, `ncrypt!WPP_SF_sDsd`, `ncrypt!NormalizeNteStatus`, `ncrypt!EtwLogNCryptOperationFailed`
- **Callers (11 across corpus):** `aadcloudap!DelegationTokenHelper::ValidateRdpAssetion`, `aadcloudap!DelegationTokenHelper::ValidateSignature`, `certcli!fsNCryptVerifySignature`, `certenroll!fsNCryptVerifySignature`, `cryptowinrt!Windows::Security::Cryptography::Core::CAsymmetricPe`, `daxexec!VerifyEASignature`
- **Signature:** `std::int32_t CBNT_WINAPI NCryptVerifySignature(std::uintptr_t hKey, void* pPaddingInfo, std::uint8_t* pbHashValue, std::uint32_t cbHashValue, std::uint8_t* pbSignature, std::uint32_t cbSignature, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hKey` | `std::uintptr_t` | `in` | `8/4B` | The handle of the key to use to verify the signature. This must contain the public key portion of the key pair used to sign the data with the NCryptSignHash function. |
| 1 | `pPaddingInfo` | `void*` | `in, opt` | `8/4B` | A pointer to a structure that contains padding information. The actual type of structure this parameter points to depends on the value of the *dwFlags* parameter. When *dwFlags* is 0, this parameter must be NULL. |
| 2 | `pbHashValue` | `std::uint8_t*` | `in` | `8/4B` | The address of a buffer that contains the input to be verified. The *cbHashValue* parameter contains the size of this buffer. |
| 3 | `cbHashValue` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the *pbHashValue* buffer. |
| 4 | `pbSignature` | `std::uint8_t*` | `in` | `8/4B` | The address of a buffer that contains the signature of the data. The NCryptSignHash function is used to create the signature. The *cbSignature* parameter contains the size of this buffer. |
| 5 | `cbSignature` | `std::uint32_t` | `in` | `4/4B` | The size, in bytes, of the *pbSignature* buffer. The NCryptSignHash function is used to create the signature. |
| 6 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Flags that modify function behavior. The allowed set of flags depends on the type of key specified by the *hKey* parameter. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following: | Return code | Description | |-------------|-------------| | ERROR_SUCCESS | The function was successful.
- **Possible Error / Status Codes:** `ERROR_SUCCESS`, `NTE_BAD_SIGNATURE`, `NTE_INVALID_HANDLE`, `NTE_NO_MEMORY`, `NTE_NOT_SUPPORTED`, `NTE_SILENT_CONTEXT`, `STATUS_CANNOT_GRANT_REQUESTED_OPLOCK`, `STATUS_NO_DATA_DETECTED`, `STATUS_LONGJUMP`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeNCryptVerifySignature(0ULL, nullptr, nullptr, 0U, nullptr, 0U, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslChangeNotify`

**Kind:** `Function` | **Ordinal:** `111` | **RVA:** `0x19740` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/seccng/sslchangenotify)

Not implemented and cannot be used. In `ncrypt.dll`, it accepts 2 parameter(s) (`unused1`, `unused2`); returns `std::int32_t`.

- **Internal Behavior / Modes:** Straight-line execution (~7 decompiled lines, zero internal branches).
- **Signature:** `std::int32_t CBNT_WINAPI SslChangeNotify(std::uintptr_t unused1, std::uintptr_t unused2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `unused1` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused1. |
| 1 | `unused2` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying unused2. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `None observed in Build 26340 binary control flow (direct scalar/pointer return)`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeSslChangeNotify(0ULL, 0ULL);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslCombineKeys`

**Kind:** `Function` | **Ordinal:** `112` | **RVA:** `0x19750` | **CC:** `stdcall` | **Min Build:** `26340`

Combines keys within the Schannel/CNG TLS; delegates to `ncrypt!ValidateSslProvHandle`, `ncrypt!DebugTraceError`, `ncrypt!ValidateSslKeyHandle`, `ncrypt!SafeAllocaAllocateFromHeap`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ncrypt!ValidateSslProvHandle`, `ncrypt!DebugTraceError`, `ncrypt!ValidateSslKeyHandle`, `ncrypt!SafeAllocaAllocateFromHeap`, `ncrypt!MSCryptFree`, `ncrypt!NormalizeNteStatus`
- **Callers (1 across corpus):** `schannel!HybridEphemeralKey::GenerateKeyHandle`
- **Signature:** `std::int32_t CBNT_WINAPI SslCombineKeys(std::uint32_t* outValue, std::uint16_t wordValue, std::uintptr_t param, std::uintptr_t contextValue, void* context, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 1 | `wordValue` | `std::uint16_t` | `in` | `2/2B` | Value parameter (`std::uint16_t`) specifying word value. |
| 2 | `param` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying param. |
| 3 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 4 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 5 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_INVALID_PARAMETER`, `NTE_NOT_SUPPORTED`, `STATUS_DEVICE_PAPER_EMPTY`, `STATUS_WAIT_2`, `STATUS_LONGJUMP`
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::NCrypt::InvokeSslCombineKeys(&outValueVal, 0U, 0ULL, 0ULL, nullptr, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslComputeClientAuthHash`

**Kind:** `Function` | **Ordinal:** `113` | **RVA:** `0x111E0` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/seccng/sslcomputeclientauthhash)

Computes a hash to use during certificate authentication. In `ncrypt.dll`, it accepts 8 parameter(s) (`sslProvider`, `masterKey`, `handshakeHash`, `algId` (+4 more)); delegates to `ncrypt!ValidateSslProvHandle`, `ncrypt!DebugTraceError`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Executes 3 conditional branch(es) and 0 loop(s) across ~47 decompiled lines.
- **Direct Callees:** `ncrypt!ValidateSslProvHandle`, `ncrypt!DebugTraceError`, `ncrypt!ValidateSslKeyHandle`, `ncrypt!ValidateSslHashHandle`, `ncrypt!WPP_SF_sDsd`, `ncrypt!NormalizeNteStatus`
- **Callers (2 across corpus):** `schannel!CheckClientVerifyMessage`, `schannel!CSsl3TlsClientContext::GenerateCertVerify`
- **Signature:** `std::int32_t CBNT_WINAPI SslComputeClientAuthHash(std::uintptr_t sslProvider, std::uintptr_t masterKey, std::uintptr_t handshakeHash, const wchar_t* algId, std::uint8_t* output, std::uint32_t outputBytes, std::uint32_t* resultBytes, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `sslProvider` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying ssl provider. |
| 1 | `masterKey` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying master key. |
| 2 | `handshakeHash` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying handshake hash. |
| 3 | `algId` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying alg id. |
| 4 | `output` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output on output. |
| 5 | `outputBytes` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of output bytes. |
| 6 | `resultBytes` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving result bytes on output. |
| 7 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `STATUS_LONGJUMP`
```cpp
std::uint32_t resultBytesVal{};
const auto res = CbNt::Layers::NCrypt::InvokeSslComputeClientAuthHash(0ULL, 0ULL, 0ULL, L"", nullptr, 0U, &resultBytesVal, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslComputeEapKeyBlock`

**Kind:** `Function` | **Ordinal:** `114` | **RVA:** `0x198F0` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/seccng/sslcomputeeapkeyblock)

Computes the key block used by the Extensible Authentication Protocol (EAP).

- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 0 loop(s) across ~31 decompiled lines.
- **Direct Callees:** `ncrypt!ValidateSslProvHandle`, `ncrypt!DebugTraceError`, `ncrypt!ValidateSslKeyHandle`, `ncrypt!NormalizeNteStatus`
- **Callers (1 across corpus):** `schannel!CSsl3TlsContext::QueryEapKeyBlock`
- **Signature:** `std::int32_t CBNT_WINAPI SslComputeEapKeyBlock(std::uintptr_t sslProvider, std::uintptr_t masterKey, std::uint8_t* randoms, std::uint32_t randomsBytes, std::uint8_t* output, std::uint32_t outputBytes, std::uint32_t* resultBytes, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `sslProvider` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying ssl provider. |
| 1 | `masterKey` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying master key. |
| 2 | `randoms` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing randoms storage. |
| 3 | `randomsBytes` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of randoms bytes. |
| 4 | `output` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output on output. |
| 5 | `outputBytes` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of output bytes. |
| 6 | `resultBytes` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving result bytes on output. |
| 7 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `STATUS_LONGJUMP`
```cpp
std::uint32_t resultBytesVal{};
const auto res = CbNt::Layers::NCrypt::InvokeSslComputeEapKeyBlock(0ULL, 0ULL, nullptr, 0U, nullptr, 0U, &resultBytesVal, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslComputeFinishedHash`

**Kind:** `Function` | **Ordinal:** `115` | **RVA:** `0x11530` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/seccng/sslcomputefinishedhash)

Computes the hash sent in the finished message of the Secure Sockets Layer protocol (SSL) handshake.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ncrypt!WPP_SF_sDsd`, `ncrypt!NormalizeNteStatus`, `ncrypt!DebugTraceError`
- **Callers (7 across corpus):** `schannel!CSsl3TlsContext::DigestFinish`, `schannel!CTls13Context::GenerateBinderData`, `schannel!CSsl3TlsContext::GenerateCcsAndFinishMessage`, `schannel!CTls13Handshake<...>::GenerateFinished`, `schannel!CTls13Handshake<...>::ParseFinished`
- **Signature:** `std::int32_t CBNT_WINAPI SslComputeFinishedHash(std::uintptr_t sslProvider, std::uintptr_t masterKey, std::uintptr_t handshakeHash, std::uint8_t* output, std::uint32_t outputBytes, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `sslProvider` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying ssl provider. |
| 1 | `masterKey` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying master key. |
| 2 | `handshakeHash` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying handshake hash. |
| 3 | `output` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output on output. |
| 4 | `outputBytes` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of output bytes. |
| 5 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_INVALID_HANDLE`, `STATUS_LONGJUMP`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeSslComputeFinishedHash(0ULL, 0ULL, 0ULL, nullptr, 0U, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslComputeSessionHash`

**Kind:** `Function` | **Ordinal:** `116` | **RVA:** `0x9840` | **CC:** `stdcall` | **x86 stack:** `28B`

Computes session hash within the Schannel/CNG TLS; delegates to `ncrypt!NormalizeNteStatus`, `ncrypt!DebugTraceError`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ncrypt!WPP_SF_sDsd`, `ncrypt!NormalizeNteStatus`, `ncrypt!DebugTraceError`
- **Callers (5 across corpus):** `schannel!CTls13Handshake<...>::GenerateCertVerifyContentHash`, `schannel!MakeEccDhPskSessionKeysHelper`, `schannel!CSsl3TlsContext::MakeRsaKeyXParameterList`, `schannel!MakeRsaSessionKeysHelper`
- **Signature:** `std::int32_t CBNT_WINAPI SslComputeSessionHash(std::uintptr_t sslProvider, std::uintptr_t masterKey, std::uintptr_t handshakeHash, std::uint8_t* output, std::uint32_t outputBytes, std::uint32_t* resultBytes, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `sslProvider` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying ssl provider. |
| 1 | `masterKey` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying master key. |
| 2 | `handshakeHash` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying handshake hash. |
| 3 | `output` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output on output. |
| 4 | `outputBytes` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of output bytes. |
| 5 | `resultBytes` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving result bytes on output. |
| 6 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_NOT_SUPPORTED`, `NTE_INVALID_HANDLE`, `STATUS_LONGJUMP`
```cpp
std::uint32_t resultBytesVal{};
const auto res = CbNt::Layers::NCrypt::InvokeSslComputeSessionHash(0ULL, 0ULL, 0ULL, nullptr, 0U, &resultBytesVal, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslCreateClientAuthHash`

**Kind:** `Function` | **Ordinal:** `117` | **RVA:** `0x52E0` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/seccng/sslcreateclientauthhash)

Retrieves a handle to the handshake hash that is used for client authentication.

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`); Dynamically allocates temporary or output heap memory.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ntdll!RtlAllocateHeap`, `ncrypt!WPP_SF_sDsd`, `ncrypt!NormalizeNteStatus`, `ncrypt!MSCryptFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `schannel!CSsl3TlsContext::InitHandshakeHash`
- **Signature:** `std::int32_t CBNT_WINAPI SslCreateClientAuthHash(std::uintptr_t contextValue, std::uint64_t* outQword, std::uintptr_t contextValue2, std::uint32_t flags, std::uintptr_t contextValue3, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 1 | `outQword` | `std::uint64_t*` | `out` | `8/4B` | Pointer (`std::uint64_t*`) to caller-supplied storage receiving out qword on output. |
| 2 | `contextValue2` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value2. |
| 3 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 4 | `contextValue3` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value3. |
| 5 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_NOT_SUPPORTED`, `NTE_NO_MEMORY`, `NTE_INVALID_PARAMETER`, `NTE_INVALID_HANDLE`, `STATUS_DEVICE_PAPER_EMPTY`, `STATUS_WAIT_2`, `STATUS_LONGJUMP`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uint64_t outQwordVal{};
const auto res = CbNt::Layers::NCrypt::InvokeSslCreateClientAuthHash(0ULL, &outQwordVal, 0ULL, 0U, 0ULL, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslCreateEphemeralKey`

**Kind:** `Function` | **Ordinal:** `118` | **RVA:** `0x123D0` | **CC:** `stdcall` | **x86 stack:** `36B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/seccng/sslcreateephemeralkey)

Creates an ephemeral key for use during the authentication that occurs during the Secure Sockets Layer protocol (SSL) handshake.

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`); Dynamically allocates temporary or output heap memory.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ntdll!RtlAllocateHeap`, `ncrypt!NormalizeNteStatus`, `ncrypt!WPP_SF_sDsd`, `ntdll!RtlFreeHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (6 across corpus):** `schannel!KemKeyFactory::ConstructTls13EphemeralKey`, `schannel!DhGetEphemKey`, `schannel!CSsl3TlsClientContext::EccGenerateClientExchangeValu`, `schannel!EccGetEphemKey`, `schannel!CSslCredential::GetSingleUseEcdheKeyInfo`, `schannel!CSsl3TlsServerContext::RsaGenerateServerExchangeValu`
- **Signature:** `std::int32_t CBNT_WINAPI SslCreateEphemeralKey(std::uintptr_t contextValue, std::uint64_t* outQword, std::uintptr_t contextValue2, std::uint32_t flags, std::uint8_t* outputBytes, std::int32_t value, std::uintptr_t contextValue3, std::int32_t value2, std::int32_t value3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 1 | `outQword` | `std::uint64_t*` | `out` | `8/4B` | Pointer (`std::uint64_t*`) to caller-supplied storage receiving out qword on output. |
| 2 | `contextValue2` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value2. |
| 3 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 4 | `outputBytes` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output bytes on output. |
| 5 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 6 | `contextValue3` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value3. |
| 7 | `value2` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value2. |
| 8 | `value3` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value3. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_NO_MEMORY`, `NTE_INVALID_PARAMETER`, `NTE_INVALID_HANDLE`, `STATUS_DEVICE_PAPER_EMPTY`, `STATUS_WAIT_2`, `STATUS_LONGJUMP`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uint64_t outQwordVal{};
const auto res = CbNt::Layers::NCrypt::InvokeSslCreateEphemeralKey(0ULL, &outQwordVal, 0ULL, 0U, nullptr, 0, 0ULL, 0, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslCreateHandshakeHash`

**Kind:** `Function` | **Ordinal:** `119` | **RVA:** `0x11E30` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/seccng/sslcreatehandshakehash)

Obtains a hash handle that is used to hash handshake messages. In `ncrypt.dll`, it accepts 5 parameter(s) (`contextValue`, `outQword`, `contextValue2`, `flags` (+1 more)); transitions via `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`); Dynamically allocates temporary or output heap memory.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ntdll!RtlAllocateHeap`, `ncrypt!NormalizeNteStatus`, `ncrypt!WPP_SF_sDsd`, `ncrypt!DebugTraceError`, `ncrypt!MSCryptFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (3 across corpus):** `schannel!CTls13ClientHandshake::GenerateBinderEntry`, `schannel!CSsl3TlsContext::InitHandshakeHash`, `schannel!CTls13ServerContext::VerifyBinder`
- **Signature:** `std::int32_t CBNT_WINAPI SslCreateHandshakeHash(std::uintptr_t contextValue, std::uint64_t* outQword, std::uintptr_t contextValue2, std::uint32_t flags, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 1 | `outQword` | `std::uint64_t*` | `out` | `8/4B` | Pointer (`std::uint64_t*`) to caller-supplied storage receiving out qword on output. |
| 2 | `contextValue2` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value2. |
| 3 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 4 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_NO_MEMORY`, `NTE_INVALID_PARAMETER`, `NTE_INVALID_HANDLE`, `STATUS_DEVICE_PAPER_EMPTY`, `STATUS_WAIT_2`, `STATUS_LONGJUMP`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uint64_t outQwordVal{};
const auto res = CbNt::Layers::NCrypt::InvokeSslCreateHandshakeHash(0ULL, &outQwordVal, 0ULL, 0U, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslDecrementProviderReferenceCount`

**Kind:** `Function` | **Ordinal:** `120` | **RVA:** `0x9650` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/seccng/ssldecrementproviderreferencecount)

Decrements the references to the Secure Sockets Layer protocol (SSL) provider.

- **Internal Behavior / Modes:** Executes 3 conditional branch(es) and 0 loop(s) across ~37 decompiled lines.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ncrypt!WPP_SF_sDsd`, `ncrypt!UnloadProvider`, `ntdll!memset`, `ncrypt!MSCryptFree`
- **Callers (4 across corpus):** `schannel!CSslUserContext::`vector deleting destructor'`, `schannel!CSslUserContext::CleanupUserContext`, `schannel!CCipherMill::DeferenceProvider`, `schannel!CTls13ClientContext::GenerateHello`
- **Signature:** `std::int32_t CBNT_WINAPI SslDecrementProviderReferenceCount(std::uintptr_t sslProvider)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `sslProvider` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying ssl provider. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `STATUS_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeSslDecrementProviderReferenceCount(0ULL);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslDecryptPacket`

**Kind:** `Function` | **Ordinal:** `121` | **RVA:** `0x8080` | **CC:** `stdcall` | **x86 stack:** `40B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/seccng/ssldecryptpacket)

Decrypts a single Secure Sockets Layer protocol (SSL) packet. In `ncrypt.dll`, it accepts 9 parameter(s) (`sslProvider`, `key`, `input`, `inputBytes` (+5 more)); delegates to `ncrypt!WPP_SF_sDsd`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Dispatches `switch (hr)` across 4 case(s) (incl. `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_NOT_SUPPORTED`, `STATUS_INTERNAL_ERROR`, `STATUS_DLL_NOT_FOUND`); Checks flag/bitmask branch(es): `hr & 0x1FFF0000`.
- **Direct Callees:** `ncrypt!WPP_SF_sDsd`
- **Callers (4 across corpus):** `schannel!Tls13DecryptHandler`, `schannel!TlsDecryptHandler`, `schannel!TlsDecryptMessage`, `schannel!CSsl3TlsContext::UnwrapMessage`
- **Signature:** `std::int32_t CBNT_WINAPI SslDecryptPacket(std::uintptr_t sslProvider, std::uintptr_t key, const std::uint8_t* input, std::uint32_t inputBytes, std::uint8_t* output, std::uint32_t outputBytes, std::uint32_t* resultBytes, std::uint64_t sequenceNumber, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `sslProvider` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying ssl provider. |
| 1 | `key` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying key. |
| 2 | `input` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying input input data. |
| 3 | `inputBytes` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of input bytes. |
| 4 | `output` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output on output. |
| 5 | `outputBytes` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of output bytes. |
| 6 | `resultBytes` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving result bytes on output. |
| 7 | `sequenceNumber` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying sequence number. |
| 8 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_INVALID_HANDLE`, `S_OK`, `NTE_NO_MEMORY`, `NTE_NOT_SUPPORTED`, `NTE_INTERNAL_ERROR`, `NTE_PROV_DLL_NOT_FOUND`, `NTE_BAD_SIGNATURE`, `NTE_PROVIDER_DLL_FAIL`, `NTE_INVALID_PARAMETER`, `RO_E_CANNOT_ACTIVATE_UNIVERSAL_APPLICATION_SERVER`, `NTE_BUFFER_TOO_SMALL`, `ERROR_INVALID_PASSWORDNAME`, `ERROR_CANCELLED`, `ERROR_INVALID_WINDOW_HANDLE`, `STATUS_INVALID_IMAGE_FORMAT`, `STATUS_DLL_NOT_FOUND`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_NOT_SUPPORTED`, `STATUS_INTERNAL_ERROR`, `STATUS_DLL_INIT_FAILED`, `STATUS_ENTRYPOINT_NOT_FOUND`, `STATUS_INVALID_SIGNATURE`, `STATUS_INVALID_HANDLE`, `STATUS_OBJECT_NAME_EXISTS`
```cpp
std::uint32_t resultBytesVal{};
const auto res = CbNt::Layers::NCrypt::InvokeSslDecryptPacket(0ULL, 0ULL, nullptr, 0U, nullptr, 0U, &resultBytesVal, 0ULL, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslDeriveSessionTicketKey`

**Kind:** `Function` | **Ordinal:** `122` | **RVA:** `0x199B0` | **CC:** `stdcall` | **x86 stack:** `32B`

Derives session ticket key within the Schannel/CNG TLS; delegates to `ncrypt!ValidateSslProvHandle`, `ncrypt!DebugTraceError`, `ncrypt!SafeAllocaAllocateFromHeap`, `ncrypt!MSCryptFree`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ncrypt!ValidateSslProvHandle`, `ncrypt!DebugTraceError`, `ncrypt!SafeAllocaAllocateFromHeap`, `ncrypt!MSCryptFree`, `ncrypt!NormalizeNteStatus`
- **Callers (1 across corpus):** `schannel!CTlsSessionTicketManager::ConfigureSessionTicketKeys`
- **Signature:** `std::int32_t CBNT_WINAPI SslDeriveSessionTicketKey(std::uint32_t* outValue, std::uint32_t flags, std::uintptr_t contextValue, std::uint32_t flags2, std::uintptr_t contextValue2, std::int32_t value, void* context, std::int32_t value2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 1 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 2 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 3 | `flags2` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags2 behavior. |
| 4 | `contextValue2` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value2. |
| 5 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 6 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 7 | `value2` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value2. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_INVALID_PARAMETER`, `NTE_NOT_SUPPORTED`, `STATUS_WAIT_2`, `STATUS_DEVICE_PAPER_EMPTY`
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::NCrypt::InvokeSslDeriveSessionTicketKey(&outValueVal, 0U, 0ULL, 0U, 0ULL, 0, nullptr, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslDuplicateTranscriptHash`

**Kind:** `Function` | **Ordinal:** `123` | **RVA:** `0x19B20` | **CC:** `stdcall` | **x86 stack:** `16B`

Duplicates transcript hash within the Schannel/CNG TLS; delegates to `ncrypt!ValidateSslProvHandle`, `ncrypt!ValidateSslHashHandle`, `ncrypt!DebugTraceError`, `ncrypt!SafeAllocaAllocateFromHeap`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ncrypt!ValidateSslProvHandle`, `ncrypt!ValidateSslHashHandle`, `ncrypt!DebugTraceError`, `ncrypt!SafeAllocaAllocateFromHeap`, `ncrypt!MSCryptFree`, `ncrypt!NormalizeNteStatus`
- **Callers (4 across corpus):** `schannel!CTls13ClientHandshake::GenerateBinderEntry`, `schannel!CTls13Context::HashPostHandshakeMessage`, `schannel!CTls13ClientContext::UpdateHandshakeHash`, `schannel!CTls13ServerContext::VerifyBinder`
- **Signature:** `std::int32_t CBNT_WINAPI SslDuplicateTranscriptHash(std::uintptr_t sslProvider, std::uintptr_t sourceHash, std::uintptr_t* outDuplicateHash, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `sslProvider` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying ssl provider. |
| 1 | `sourceHash` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying source hash. |
| 2 | `outDuplicateHash` | `std::uintptr_t*` | `out` | `8/4B` | Pointer (`std::uintptr_t*`) to caller-supplied storage receiving out duplicate hash on output. |
| 3 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_INVALID_PARAMETER`, `NTE_NOT_SUPPORTED`, `STATUS_LONGJUMP`, `STATUS_WAIT_2`, `STATUS_DEVICE_PAPER_EMPTY`
```cpp
std::uintptr_t outDuplicateHashVal{};
const auto res = CbNt::Layers::NCrypt::InvokeSslDuplicateTranscriptHash(0ULL, 0ULL, &outDuplicateHashVal, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslEncryptPacket`

**Kind:** `Function` | **Ordinal:** `124` | **RVA:** `0x6E40` | **CC:** `stdcall` | **x86 stack:** `44B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/seccng/sslencryptpacket)

Encrypts a single Secure Sockets Layer protocol (SSL) packet. In `ncrypt.dll`, it accepts 10 parameter(s) (`sslProvider`, `key`, `input`, `inputBytes` (+6 more)); delegates to `ncrypt!WPP_SF_sDsd`, `ncrypt!DebugTraceError`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Dispatches `switch (hr)` across 14 case(s) (incl. `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_NOT_SUPPORTED`, `STATUS_INTERNAL_ERROR`, `STATUS_DLL_NOT_FOUND`, `1359`, `2`); Checks flag/bitmask branch(es): `hr & 0x1FFF0000`.
- **Direct Callees:** `ncrypt!WPP_SF_sDsd`, `ncrypt!DebugTraceError`
- **Callers (5 across corpus):** `schannel!CTls13Record::EncryptRecord`, `schannel!CSslUserContext::GenerateKeyUpdateRecord`, `schannel!SslSealMessageConnection`, `schannel!SslSealMessageStream`, `schannel!CSsl3TlsContext::WrapMessage`
- **Signature:** `std::int32_t CBNT_WINAPI SslEncryptPacket(std::uintptr_t sslProvider, std::uintptr_t key, const std::uint8_t* input, std::uint32_t inputBytes, std::uint8_t* output, std::uint32_t outputBytes, std::uint32_t* resultBytes, std::uint64_t sequenceNumber, std::uint32_t contentType, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `sslProvider` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying ssl provider. |
| 1 | `key` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying key. |
| 2 | `input` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying input input data. |
| 3 | `inputBytes` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of input bytes. |
| 4 | `output` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output on output. |
| 5 | `outputBytes` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of output bytes. |
| 6 | `resultBytes` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving result bytes on output. |
| 7 | `sequenceNumber` | `std::uint64_t` | `in` | `8/8B` | Value parameter (`std::uint64_t`) specifying sequence number. |
| 8 | `contentType` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying content type. |
| 9 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_INVALID_HANDLE`, `S_OK`, `NTE_NO_MEMORY`, `NTE_NOT_SUPPORTED`, `NTE_INTERNAL_ERROR`, `NTE_PROV_DLL_NOT_FOUND`, `NTE_BAD_SIGNATURE`, `ERROR_INVALID_PASSWORDNAME`, `ERROR_CANCELLED`, `ERROR_INVALID_WINDOW_HANDLE`, `NTE_INVALID_PARAMETER`, `RO_E_CANNOT_ACTIVATE_UNIVERSAL_APPLICATION_SERVER`, `NTE_BUFFER_TOO_SMALL`, `NTE_PROVIDER_DLL_FAIL`, `ERROR_ARITHMETIC_OVERFLOW`, `NTE_NOT_FOUND`, `NTE_PERM`, `ERROR_DISK_FULL`, `NTE_EXISTS`, `STATUS_INVALID_IMAGE_FORMAT`, `STATUS_DLL_NOT_FOUND`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_NOT_SUPPORTED`, `STATUS_INTERNAL_ERROR`
```cpp
std::uint32_t resultBytesVal{};
const auto res = CbNt::Layers::NCrypt::InvokeSslEncryptPacket(0ULL, 0ULL, nullptr, 0U, nullptr, 0U, &resultBytesVal, 0ULL, 0U, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslEnumCipherSuites`

**Kind:** `Function` | **Ordinal:** `125` | **RVA:** `0x18B30` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/seccng/sslenumciphersuites)

Enumerates the cipher suites supported by a Secure Sockets Layer protocol (SSL) protocol provider.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ncrypt!ValidateSslProvHandle`, `ncrypt!WPP_SF_sDsd`, `ncrypt!ValidateSslKeyHandle`, `ncrypt!SafeAllocaAllocateFromHeap`, `ncrypt!DebugTraceError`, `ncrypt!MSCryptFree`, `ncrypt!MSCryptAddMemoryBuffer`, `ncrypt!NormalizeNteStatus`
- **Callers (1 across corpus):** `schannel!CCipherMill::LoadCipherTables`
- **Signature:** `std::int32_t CBNT_WINAPI SslEnumCipherSuites(std::uint32_t* outValue, std::uintptr_t contextValue, std::uint64_t* outQword, std::uint64_t* outQword2, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 1 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 2 | `outQword` | `std::uint64_t*` | `out` | `8/4B` | Pointer (`std::uint64_t*`) to caller-supplied storage receiving out qword on output. |
| 3 | `outQword2` | `std::uint64_t*` | `out` | `8/4B` | Pointer (`std::uint64_t*`) to caller-supplied storage receiving out qword2 on output. |
| 4 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_INVALID_PARAMETER`, `NTE_INVALID_HANDLE`, `STATUS_LONGJUMP`, `STATUS_WAIT_2`, `STATUS_DEVICE_PAPER_EMPTY`
```cpp
std::uint32_t outValueVal{};
std::uint64_t outQwordVal{};
std::uint64_t outQword2Val{};
const auto res = CbNt::Layers::NCrypt::InvokeSslEnumCipherSuites(&outValueVal, 0ULL, &outQwordVal, &outQword2Val, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslEnumCipherSuitesEx`

**Kind:** `Function` | **Ordinal:** `126` | **RVA:** `0x2000` | **CC:** `stdcall` | **x86 stack:** `20B`

Enumerates cipher suites ex within the Schannel/CNG TLS; delegates to `ncrypt!ValidateSslProvHandle`, `ncrypt!SafeAllocaAllocateFromHeap`, `ncrypt!MSCryptAddMemoryBuffer`, `ncrypt!NormalizeNteStatus`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ncrypt!ValidateSslProvHandle`, `ncrypt!SafeAllocaAllocateFromHeap`, `ncrypt!MSCryptAddMemoryBuffer`, `ncrypt!WPP_SF_sDsd`, `ncrypt!NormalizeNteStatus`, `ncrypt!ValidateSslKeyHandle`, `ncrypt!DebugTraceError`, `ncrypt!MSCryptFree`
- **Callers (1 across corpus):** `schannel!CCipherMill::LoadCipherTables`
- **Signature:** `std::int32_t CBNT_WINAPI SslEnumCipherSuitesEx(std::uint32_t* outValue, std::uintptr_t contextValue, std::uint64_t* outQword, std::uint64_t* outQword2, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 1 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 2 | `outQword` | `std::uint64_t*` | `out` | `8/4B` | Pointer (`std::uint64_t*`) to caller-supplied storage receiving out qword on output. |
| 3 | `outQword2` | `std::uint64_t*` | `out` | `8/4B` | Pointer (`std::uint64_t*`) to caller-supplied storage receiving out qword2 on output. |
| 4 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_INVALID_PARAMETER`, `NTE_INVALID_HANDLE`, `NTE_NOT_SUPPORTED`, `STATUS_LONGJUMP`, `STATUS_WAIT_2`, `STATUS_DEVICE_PAPER_EMPTY`
```cpp
std::uint32_t outValueVal{};
std::uint64_t outQwordVal{};
std::uint64_t outQword2Val{};
const auto res = CbNt::Layers::NCrypt::InvokeSslEnumCipherSuitesEx(&outValueVal, 0ULL, &outQwordVal, &outQword2Val, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslEnumEccCurves`

**Kind:** `Function` | **Ordinal:** `127` | **RVA:** `0x1010` | **CC:** `stdcall` | **x86 stack:** `16B`

Enumerates ecc curves within the Schannel/CNG TLS; delegates to `ncrypt!ValidateSslProvHandle`, `ncrypt!SafeAllocaAllocateFromHeap`, `ncrypt!MSCryptAddMemoryBuffer`, `ncrypt!DebugTraceError`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ncrypt!ValidateSslProvHandle`, `ncrypt!WPP_SF_sDsd`, `ncrypt!SafeAllocaAllocateFromHeap`, `ncrypt!MSCryptAddMemoryBuffer`, `ncrypt!DebugTraceError`, `ncrypt!NormalizeNteStatus`
- **Callers (2 across corpus):** `schannel!CCipherMill::GetEccCurveType`, `schannel!CCipherMill::LoadCipherTables`
- **Signature:** `std::int32_t CBNT_WINAPI SslEnumEccCurves(std::uintptr_t sslProvider, std::uint32_t* outCurveCount, void** outCurves, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `sslProvider` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying ssl provider. |
| 1 | `outCurveCount` | `std::uint32_t*` | `inout` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out curve count on output. |
| 2 | `outCurves` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out curves. |
| 3 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_INVALID_PARAMETER`, `NTE_NOT_SUPPORTED`, `NTE_INVALID_HANDLE`, `STATUS_DEVICE_PAPER_EMPTY`, `STATUS_WAIT_2`, `STATUS_LONGJUMP`
```cpp
std::uint32_t outCurveCountVal{};
void* outCurvesOut = nullptr;
const auto res = CbNt::Layers::NCrypt::InvokeSslEnumEccCurves(0ULL, &outCurveCountVal, &outCurvesOut, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslEnumGroups`

**Kind:** `Function` | **Ordinal:** `128` | **RVA:** `0x19C90` | **CC:** `stdcall` | **Min Build:** `26340`

Enumerates groups within the Schannel/CNG TLS; delegates to `ncrypt!ValidateSslProvHandle`, `ncrypt!DebugTraceError`, `ncrypt!NormalizeNteStatus`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ncrypt!ValidateSslProvHandle`, `ncrypt!DebugTraceError`, `ncrypt!NormalizeNteStatus`
- **Callers (1 across corpus):** `schannel!MasterKeyExchangeInfo::Construct`
- **Signature:** `std::int32_t CBNT_WINAPI SslEnumGroups(std::uintptr_t sslProvider, void** outGroups, std::uint32_t* outGroupCount, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `sslProvider` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying ssl provider. |
| 1 | `outGroups` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out groups. |
| 2 | `outGroupCount` | `std::uint32_t*` | `inout` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out group count on output. |
| 3 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_INVALID_PARAMETER`, `NTE_BAD_FLAGS`, `S_OK`, `NTE_NOT_SUPPORTED`, `NTE_INVALID_HANDLE`
```cpp
void* outGroupsOut = nullptr;
std::uint32_t outGroupCountVal{};
const auto res = CbNt::Layers::NCrypt::InvokeSslEnumGroups(0ULL, &outGroupsOut, &outGroupCountVal, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslEnumProtocolProviders`

**Kind:** `Function` | **Ordinal:** `129` | **RVA:** `0x135B0` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/seccng/sslenumprotocolproviders)

Returns an array of installed Secure Sockets Layer protocol (SSL) protocol providers.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptResolveProviders`, `ncrypt!SafeAllocaAllocateFromHeap`, `ncrypt!NormalizeNteStatus`, `ntdll!memmove`, `ncrypt!DebugTraceError`, `bcrypt!BCryptFreeBuffer`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (1 across corpus):** `schannel!CCipherMill::LoadProviderList`
- **Signature:** `std::int32_t CBNT_WINAPI SslEnumProtocolProviders(std::uint32_t* outValue, void* context, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 1 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 2 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `STATUS_WAIT_2`, `STATUS_DEVICE_PAPER_EMPTY`, `STATUS_REPARSE_GLOBAL`, `STATUS_ABANDONED`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_NO_MEMORY`, `STATUS_INTERNAL_ERROR`, `STATUS_BUFFER_OVERFLOW`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::NCrypt::InvokeSslEnumProtocolProviders(&outValueVal, nullptr, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslExpandBinderKey`

**Kind:** `Function` | **Ordinal:** `130` | **RVA:** `0x129B0` | **CC:** `stdcall` | **x86 stack:** `20B`

Expands binder key within the Schannel/CNG TLS; delegates to `ntdll!RtlAllocateHeap`, `ncrypt!NormalizeNteStatus`, `ncrypt!DebugTraceError`, `ncrypt!MSCryptFree`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`); Dynamically allocates temporary or output heap memory.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ntdll!RtlAllocateHeap`, `ncrypt!NormalizeNteStatus`, `ncrypt!WPP_SF_sDsd`, `ncrypt!DebugTraceError`, `ncrypt!MSCryptFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `schannel!CTls13Context::GenerateBinderData`
- **Signature:** `std::int32_t CBNT_WINAPI SslExpandBinderKey(std::uint32_t* outValue, std::uint32_t* outValue2, std::uint64_t* outQword, std::uintptr_t contextValue, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 1 | `outValue2` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value2 on output. |
| 2 | `outQword` | `std::uint64_t*` | `out` | `8/4B` | Pointer (`std::uint64_t*`) to caller-supplied storage receiving out qword on output. |
| 3 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 4 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_INVALID_PARAMETER`, `NTE_NOT_SUPPORTED`, `NTE_NO_MEMORY`, `NTE_INVALID_HANDLE`, `STATUS_DEVICE_PAPER_EMPTY`, `STATUS_WAIT_2`, `STATUS_LONGJUMP`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uint32_t outValueVal{};
std::uint32_t outValue2Val{};
std::uint64_t outQwordVal{};
const auto res = CbNt::Layers::NCrypt::InvokeSslExpandBinderKey(&outValueVal, &outValue2Val, &outQwordVal, 0ULL, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslExpandExporterMasterKey`

**Kind:** `Function` | **Ordinal:** `131` | **RVA:** `0x11930` | **CC:** `stdcall` | **x86 stack:** `24B`

Expands exporter master key within the Schannel/CNG TLS; delegates to `ntdll!RtlAllocateHeap`, `ncrypt!NormalizeNteStatus`, `ncrypt!DebugTraceError`, `ncrypt!MSCryptFree`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`); Dynamically allocates temporary or output heap memory.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ntdll!RtlAllocateHeap`, `ncrypt!NormalizeNteStatus`, `ncrypt!WPP_SF_sDsd`, `ncrypt!DebugTraceError`, `ncrypt!MSCryptFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `schannel!CTls13Context::GenerateApplicationWriteKeys`
- **Signature:** `std::int32_t CBNT_WINAPI SslExpandExporterMasterKey(std::uint32_t* outValue, std::uint32_t* outValue2, std::uint32_t* outValue3, std::uint64_t* outQword, std::uintptr_t contextValue, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 1 | `outValue2` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value2 on output. |
| 2 | `outValue3` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value3 on output. |
| 3 | `outQword` | `std::uint64_t*` | `out` | `8/4B` | Pointer (`std::uint64_t*`) to caller-supplied storage receiving out qword on output. |
| 4 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 5 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_INVALID_PARAMETER`, `NTE_NOT_SUPPORTED`, `NTE_INVALID_HANDLE`, `STATUS_DEVICE_PAPER_EMPTY`, `STATUS_WAIT_2`, `STATUS_LONGJUMP`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uint32_t outValueVal{};
std::uint32_t outValue2Val{};
std::uint32_t outValue3Val{};
std::uint64_t outQwordVal{};
const auto res = CbNt::Layers::NCrypt::InvokeSslExpandExporterMasterKey(&outValueVal, &outValue2Val, &outValue3Val, &outQwordVal, 0ULL, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslExpandNextGenTrafficKey`

**Kind:** `Function` | **Ordinal:** `132` | **RVA:** `0x19DB0` | **CC:** `stdcall` | **x86 stack:** `20B`

Expands next gen traffic key within the Schannel/CNG TLS; delegates to `ncrypt!ValidateSslProvHandle`, `ncrypt!ValidateSslKeyHandle`, `ncrypt!DebugTraceError`, `ncrypt!SafeAllocaAllocateFromHeap`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ncrypt!ValidateSslProvHandle`, `ncrypt!ValidateSslKeyHandle`, `ncrypt!DebugTraceError`, `ncrypt!SafeAllocaAllocateFromHeap`, `ncrypt!MSCryptFree`, `ncrypt!NormalizeNteStatus`
- **Callers (1 across corpus):** `schannel!UpdateTrafficSecretAndDeriveNewKey`
- **Signature:** `std::int32_t CBNT_WINAPI SslExpandNextGenTrafficKey(std::uint32_t* outValue, std::uintptr_t contextValue, void* context, std::uintptr_t contextValue2, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 1 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 3 | `contextValue2` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value2. |
| 4 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_INVALID_PARAMETER`, `NTE_NOT_SUPPORTED`, `STATUS_LONGJUMP`, `STATUS_DEVICE_PAPER_EMPTY`, `STATUS_WAIT_2`
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::NCrypt::InvokeSslExpandNextGenTrafficKey(&outValueVal, 0ULL, nullptr, 0ULL, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslExpandPreSharedKey`

**Kind:** `Function` | **Ordinal:** `133` | **RVA:** `0x90C0` | **CC:** `stdcall` | **x86 stack:** `28B`

Expands pre shared key within the Schannel/CNG TLS; delegates to `ntdll!RtlAllocateHeap`, `ncrypt!NormalizeNteStatus`, `ncrypt!DebugTraceError`, `ncrypt!MSCryptFree`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`); Dynamically allocates temporary or output heap memory.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ntdll!RtlAllocateHeap`, `ncrypt!NormalizeNteStatus`, `ncrypt!WPP_SF_sDsd`, `ncrypt!DebugTraceError`, `ncrypt!MSCryptFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `schannel!CTls13Context::GenerateBinderData`
- **Signature:** `std::int32_t CBNT_WINAPI SslExpandPreSharedKey(std::uint32_t* outValue, std::uint32_t* outValue2, std::uintptr_t contextValue, std::uint32_t flags, std::uint64_t* outQword, std::uintptr_t contextValue2, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 1 | `outValue2` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value2 on output. |
| 2 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 3 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 4 | `outQword` | `std::uint64_t*` | `out` | `8/4B` | Pointer (`std::uint64_t*`) to caller-supplied storage receiving out qword on output. |
| 5 | `contextValue2` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value2. |
| 6 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_INVALID_PARAMETER`, `NTE_NOT_SUPPORTED`, `NTE_NO_MEMORY`, `NTE_INVALID_HANDLE`, `STATUS_DEVICE_PAPER_EMPTY`, `STATUS_WAIT_2`, `STATUS_LONGJUMP`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uint32_t outValueVal{};
std::uint32_t outValue2Val{};
std::uint64_t outQwordVal{};
const auto res = CbNt::Layers::NCrypt::InvokeSslExpandPreSharedKey(&outValueVal, &outValue2Val, 0ULL, 0U, &outQwordVal, 0ULL, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslExpandResumptionMasterKey`

**Kind:** `Function` | **Ordinal:** `134` | **RVA:** `0x11B80` | **CC:** `stdcall` | **x86 stack:** `24B`

Expands resumption master key within the Schannel/CNG TLS; delegates to `ntdll!RtlAllocateHeap`, `ncrypt!NormalizeNteStatus`, `ncrypt!MSCryptFree`, `ncrypt!DebugTraceError`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`); Dynamically allocates temporary or output heap memory.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ntdll!RtlAllocateHeap`, `ncrypt!NormalizeNteStatus`, `ncrypt!WPP_SF_sDsd`, `ncrypt!MSCryptFree`, `ncrypt!DebugTraceError`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (2 across corpus):** `schannel!CTls13ServerContext::PrepareNextSessionTicket`, `schannel!CTls13ClientContext::ProcessHandshake`
- **Signature:** `std::int32_t CBNT_WINAPI SslExpandResumptionMasterKey(std::uint32_t* outValue, std::uint32_t* outValue2, std::uint32_t* outValue3, std::uint64_t* outQword, std::uintptr_t contextValue, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 1 | `outValue2` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value2 on output. |
| 2 | `outValue3` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value3 on output. |
| 3 | `outQword` | `std::uint64_t*` | `out` | `8/4B` | Pointer (`std::uint64_t*`) to caller-supplied storage receiving out qword on output. |
| 4 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 5 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_INVALID_PARAMETER`, `NTE_NOT_SUPPORTED`, `NTE_NO_MEMORY`, `NTE_INVALID_HANDLE`, `STATUS_DEVICE_PAPER_EMPTY`, `STATUS_WAIT_2`, `STATUS_LONGJUMP`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uint32_t outValueVal{};
std::uint32_t outValue2Val{};
std::uint32_t outValue3Val{};
std::uint64_t outQwordVal{};
const auto res = CbNt::Layers::NCrypt::InvokeSslExpandResumptionMasterKey(&outValueVal, &outValue2Val, &outValue3Val, &outQwordVal, 0ULL, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslExpandTrafficKeys`

**Kind:** `Function` | **Ordinal:** `135` | **RVA:** `0x9E30` | **CC:** `stdcall` | **x86 stack:** `28B`

Expands traffic keys within the Schannel/CNG TLS; delegates to `ntdll!RtlAllocateHeap`, `ncrypt!NormalizeNteStatus`, `ncrypt!DebugTraceError`, `ncrypt!MSCryptFree`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`); Dynamically allocates temporary or output heap memory.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ntdll!RtlAllocateHeap`, `ncrypt!NormalizeNteStatus`, `ncrypt!WPP_SF_sDsd`, `ncrypt!DebugTraceError`, `ncrypt!MSCryptFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (2 across corpus):** `schannel!CTls13Context::ExpandTrafficAndWriteKeys`, `schannel!CTls13Context::GenerateApplicationWriteKeys`
- **Signature:** `std::int32_t CBNT_WINAPI SslExpandTrafficKeys(std::uint32_t* outValue, std::uint32_t* outValue2, std::uint32_t* outValue3, std::uint64_t* outQword, std::uint64_t* outQword2, std::uintptr_t contextValue, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 1 | `outValue2` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value2 on output. |
| 2 | `outValue3` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value3 on output. |
| 3 | `outQword` | `std::uint64_t*` | `out` | `8/4B` | Pointer (`std::uint64_t*`) to caller-supplied storage receiving out qword on output. |
| 4 | `outQword2` | `std::uint64_t*` | `out` | `8/4B` | Pointer (`std::uint64_t*`) to caller-supplied storage receiving out qword2 on output. |
| 5 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 6 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_INVALID_PARAMETER`, `NTE_NOT_SUPPORTED`, `NTE_NO_MEMORY`, `STATUS_LONGJUMP`, `STATUS_WAIT_2`, `STATUS_DEVICE_PAPER_EMPTY`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uint32_t outValueVal{};
std::uint32_t outValue2Val{};
std::uint32_t outValue3Val{};
std::uint64_t outQwordVal{};
std::uint64_t outQword2Val{};
const auto res = CbNt::Layers::NCrypt::InvokeSslExpandTrafficKeys(&outValueVal, &outValue2Val, &outValue3Val, &outQwordVal, &outQword2Val, 0ULL, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslExpandWriteKey`

**Kind:** `Function` | **Ordinal:** `136` | **RVA:** `0x10180` | **CC:** `stdcall` | **x86 stack:** `20B`

Expands write key within the Schannel/CNG TLS; delegates to `ntdll!RtlAllocateHeap`, `ncrypt!NormalizeNteStatus`, `ncrypt!MSCryptFree`, `ncrypt!DebugTraceError`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`); Dynamically allocates temporary or output heap memory.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ntdll!RtlAllocateHeap`, `ncrypt!NormalizeNteStatus`, `ncrypt!WPP_SF_sDsd`, `ncrypt!MSCryptFree`, `ncrypt!DebugTraceError`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (3 across corpus):** `schannel!CTls13Context::ExpandTrafficAndWriteKeys`, `schannel!CTls13Context::GenerateApplicationWriteKeys`, `schannel!UpdateTrafficSecretAndDeriveNewKey`
- **Signature:** `std::int32_t CBNT_WINAPI SslExpandWriteKey(std::uint32_t* outValue, std::uint32_t* outValue2, std::uint64_t* outQword, std::uintptr_t contextValue, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 1 | `outValue2` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value2 on output. |
| 2 | `outQword` | `std::uint64_t*` | `out` | `8/4B` | Pointer (`std::uint64_t*`) to caller-supplied storage receiving out qword on output. |
| 3 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 4 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_INVALID_PARAMETER`, `NTE_NOT_SUPPORTED`, `NTE_INVALID_HANDLE`, `STATUS_DEVICE_PAPER_EMPTY`, `STATUS_WAIT_2`, `STATUS_LONGJUMP`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uint32_t outValueVal{};
std::uint32_t outValue2Val{};
std::uint64_t outQwordVal{};
const auto res = CbNt::Layers::NCrypt::InvokeSslExpandWriteKey(&outValueVal, &outValue2Val, &outQwordVal, 0ULL, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslExportKey`

**Kind:** `Function` | **Ordinal:** `137` | **RVA:** `0x7C60` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/seccng/sslexportkey)

Returns an Secure Sockets Layer protocol (SSL) session key or public ephemeral key into a serialized BLOB.

- **Internal Behavior / Modes:** Dispatches `switch (hr)` across 4 case(s) (incl. `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_NOT_SUPPORTED`, `STATUS_INTERNAL_ERROR`, `STATUS_DLL_NOT_FOUND`); Checks flag/bitmask branch(es): `hr & 0x1FFF0000`.
- **Direct Callees:** `ncrypt!WPP_SF_sDsd`
- **Callers (8 across corpus):** `schannel!CSessionCacheServerItem::ComputeSerializedCacheItemL`, `schannel!CSsl3TlsClientContext::EccGenerateClientExchangeValu`, `schannel!CTls13Context::ExportRawSecretBytes`, `schannel!GetEphemBlobFromKey`, `schannel!EphemeralKey::GetKeyBlob`, `schannel!GetUserKeysCallback`
- **Signature:** `std::int32_t CBNT_WINAPI SslExportKey(std::uintptr_t sslProvider, std::uintptr_t key, const wchar_t* blobType, std::uint8_t* output, std::uint32_t outputBytes, std::uint32_t* resultBytes, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `sslProvider` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying ssl provider. |
| 1 | `key` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying key. |
| 2 | `blobType` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying blob type. |
| 3 | `output` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output on output. |
| 4 | `outputBytes` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of output bytes. |
| 5 | `resultBytes` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving result bytes on output. |
| 6 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_INVALID_HANDLE`, `S_OK`, `NTE_NO_MEMORY`, `NTE_NOT_SUPPORTED`, `NTE_INTERNAL_ERROR`, `NTE_PROV_DLL_NOT_FOUND`, `NTE_BAD_SIGNATURE`, `NTE_PROVIDER_DLL_FAIL`, `NTE_INVALID_PARAMETER`, `RO_E_CANNOT_ACTIVATE_UNIVERSAL_APPLICATION_SERVER`, `NTE_BUFFER_TOO_SMALL`, `ERROR_INVALID_PASSWORDNAME`, `ERROR_CANCELLED`, `ERROR_INVALID_WINDOW_HANDLE`, `STATUS_INVALID_IMAGE_FORMAT`, `STATUS_DLL_NOT_FOUND`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_NOT_SUPPORTED`, `STATUS_INTERNAL_ERROR`, `STATUS_DLL_INIT_FAILED`, `STATUS_ENTRYPOINT_NOT_FOUND`, `STATUS_INVALID_SIGNATURE`, `STATUS_INVALID_HANDLE`, `STATUS_OBJECT_NAME_EXISTS`
```cpp
std::uint32_t resultBytesVal{};
const auto res = CbNt::Layers::NCrypt::InvokeSslExportKey(0ULL, 0ULL, L"", nullptr, 0U, &resultBytesVal, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslExportKeyingMaterial`

**Kind:** `Function` | **Ordinal:** `138` | **RVA:** `0x19F30` | **CC:** `stdcall` | **x86 stack:** `40B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/seccng/sslexportkeyingmaterial)

Exports keying material per the RFC 5705 standard. In `ncrypt.dll`, it accepts 10 parameter(s) (`sslProvider`, `masterKey`, `label`, `randoms` (+6 more)); delegates to `ncrypt!ValidateSslProvHandle`, `ncrypt!ValidateSslKeyHandle`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ncrypt!ValidateSslProvHandle`, `ncrypt!ValidateSslKeyHandle`, `ncrypt!DebugTraceError`, `ncrypt!NormalizeNteStatus`
- **Callers (4 across corpus):** `schannel!CTls13Handshake<...>::ParseFinished`, `schannel!CSsl3TlsContext::QueryKeyingMaterialCommon`, `schannel!CSsl3TlsContext::SetUniqueBindings`, `schannel!SpQueryKeyingMaterial`
- **Signature:** `std::int32_t CBNT_WINAPI SslExportKeyingMaterial(std::uintptr_t sslProvider, std::uintptr_t masterKey, const char* label, std::uint8_t* randoms, std::uint32_t randomsBytes, std::uint8_t* contextValue, std::uint16_t contextValueBytes, std::uint8_t* output, std::uint32_t outputBytes, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `sslProvider` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying ssl provider. |
| 1 | `masterKey` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying master key. |
| 2 | `label` | `const char*` | `in` | `8/4B` | Pointer to a null-terminated narrow/ANSI/UTF-8 string specifying label. |
| 3 | `randoms` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing randoms storage. |
| 4 | `randomsBytes` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of randoms bytes. |
| 5 | `contextValue` | `std::uint8_t*` | `inout, opt` | `8/4B` | Pointer (`std::uint8_t*`) referencing context value storage. |
| 6 | `contextValueBytes` | `std::uint16_t` | `in` | `2/2B` | Count or size value (`std::uint16_t`) specifying the extent of context value bytes. |
| 7 | `output` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output on output. |
| 8 | `outputBytes` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of output bytes. |
| 9 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_NOT_SUPPORTED`, `STATUS_LONGJUMP`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeSslExportKeyingMaterial(0ULL, 0ULL, "", nullptr, 0U, nullptr, 0U, nullptr, 0U, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslExtractEarlyKey`

**Kind:** `Function` | **Ordinal:** `139` | **RVA:** `0x11690` | **CC:** `stdcall` | **x86 stack:** `28B`

Executes Schannel/CNG TLS `extract early key` operation in `ncrypt.dll`; delegates to `ntdll!RtlAllocateHeap`, `ncrypt!NormalizeNteStatus`, `ncrypt!MSCryptFree`, `ncrypt!DebugTraceError`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`); Dynamically allocates temporary or output heap memory.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ntdll!RtlAllocateHeap`, `ncrypt!NormalizeNteStatus`, `ncrypt!WPP_SF_sDsd`, `ncrypt!MSCryptFree`, `ncrypt!DebugTraceError`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (2 across corpus):** `schannel!CTls13Context::GenerateBinderData`, `schannel!CTls13Context::GenerateHandshakeSecret`
- **Signature:** `std::int32_t CBNT_WINAPI SslExtractEarlyKey(std::uint32_t* outValue, std::uint32_t* outValue2, std::uint64_t* outQword, std::uint32_t flags, std::uint8_t* outputBytes, std::uintptr_t contextValue, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 1 | `outValue2` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value2 on output. |
| 2 | `outQword` | `std::uint64_t*` | `out` | `8/4B` | Pointer (`std::uint64_t*`) to caller-supplied storage receiving out qword on output. |
| 3 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 4 | `outputBytes` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output bytes on output. |
| 5 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 6 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_NOT_SUPPORTED`, `NTE_INVALID_PARAMETER`, `NTE_INVALID_HANDLE`, `STATUS_DEVICE_PAPER_EMPTY`, `STATUS_WAIT_2`, `STATUS_LONGJUMP`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uint32_t outValueVal{};
std::uint32_t outValue2Val{};
std::uint64_t outQwordVal{};
const auto res = CbNt::Layers::NCrypt::InvokeSslExtractEarlyKey(&outValueVal, &outValue2Val, &outQwordVal, 0U, nullptr, 0ULL, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslExtractHandshakeKey`

**Kind:** `Function` | **Ordinal:** `140` | **RVA:** `0x11320` | **CC:** `stdcall` | **x86 stack:** `28B`

Executes Schannel/CNG TLS `extract handshake key` operation in `ncrypt.dll`; delegates to `ntdll!RtlAllocateHeap`, `ncrypt!NormalizeNteStatus`, `ncrypt!DebugTraceError`, `ncrypt!MSCryptFree`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`); Dynamically allocates temporary or output heap memory.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ntdll!RtlAllocateHeap`, `ncrypt!NormalizeNteStatus`, `ncrypt!DebugTraceError`, `ncrypt!MSCryptFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `schannel!CTls13Context::GenerateHandshakeSecret`
- **Signature:** `std::int32_t CBNT_WINAPI SslExtractHandshakeKey(std::uint32_t* outValue, std::uint32_t* outValue2, std::uint32_t* outValue3, std::uint32_t* outValue4, std::uint64_t* outQword, std::uintptr_t contextValue, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 1 | `outValue2` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value2 on output. |
| 2 | `outValue3` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value3 on output. |
| 3 | `outValue4` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value4 on output. |
| 4 | `outQword` | `std::uint64_t*` | `out` | `8/4B` | Pointer (`std::uint64_t*`) to caller-supplied storage receiving out qword on output. |
| 5 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 6 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_INVALID_PARAMETER`, `NTE_NOT_SUPPORTED`, `STATUS_LONGJUMP`, `STATUS_WAIT_2`, `STATUS_DEVICE_PAPER_EMPTY`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uint32_t outValueVal{};
std::uint32_t outValue2Val{};
std::uint32_t outValue3Val{};
std::uint32_t outValue4Val{};
std::uint64_t outQwordVal{};
const auto res = CbNt::Layers::NCrypt::InvokeSslExtractHandshakeKey(&outValueVal, &outValue2Val, &outValue3Val, &outValue4Val, &outQwordVal, 0ULL, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslExtractMasterKey`

**Kind:** `Function` | **Ordinal:** `141` | **RVA:** `0x12640` | **CC:** `stdcall` | **x86 stack:** `20B`

Executes Schannel/CNG TLS `extract master key` operation in `ncrypt.dll`; delegates to `ntdll!RtlAllocateHeap`, `ncrypt!NormalizeNteStatus`, `ncrypt!DebugTraceError`, `ncrypt!MSCryptFree`; reaches syscall(s) `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`.

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`); Dynamically allocates temporary or output heap memory.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ntdll!RtlAllocateHeap`, `ncrypt!NormalizeNteStatus`, `ncrypt!WPP_SF_sDsd`, `ncrypt!DebugTraceError`, `ncrypt!MSCryptFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `schannel!CTls13Context::GenerateApplicationWriteKeys`
- **Signature:** `std::int32_t CBNT_WINAPI SslExtractMasterKey(std::uint32_t* outValue, std::uint32_t* outValue2, std::uint64_t* outQword, std::uintptr_t contextValue, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 1 | `outValue2` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value2 on output. |
| 2 | `outQword` | `std::uint64_t*` | `out` | `8/4B` | Pointer (`std::uint64_t*`) to caller-supplied storage receiving out qword on output. |
| 3 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 4 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_INVALID_PARAMETER`, `NTE_NOT_SUPPORTED`, `NTE_NO_MEMORY`, `NTE_INVALID_HANDLE`, `STATUS_DEVICE_PAPER_EMPTY`, `STATUS_WAIT_2`, `STATUS_LONGJUMP`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uint32_t outValueVal{};
std::uint32_t outValue2Val{};
std::uint64_t outQwordVal{};
const auto res = CbNt::Layers::NCrypt::InvokeSslExtractMasterKey(&outValueVal, &outValue2Val, &outQwordVal, 0ULL, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslFreeBuffer`

**Kind:** `Function` | **Ordinal:** `142` | **RVA:** `0x128A0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/seccng/sslfreebuffer)

Used to free memory that was allocated by one of the Secure Sockets Layer protocol (SSL) provider functions.

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`); Acquires synchronization primitive(s): `RtlEnterCriticalSection`.
- **Synchronization / Locks:** `RtlEnterCriticalSection`, `Critical Section`
- **Direct Callees:** `ntdll!RtlEnterCriticalSection`, `ntdll!RtlLeaveCriticalSection`, `ntdll!RtlFreeHeap`, `ncrypt!NormalizeNteStatus`, `ncrypt!DereferenceSslProvHandle`, `ncrypt!MSCryptFree`
- **Syscall Reach:** `NtAllocateVirtualMemory`, `NtClose`, `NtContinueEx`, `NtSetInformationThread`, `NtTerminateProcess`, `NtTraceEvent`, `NtWaitForAlertByThreadId`, `NtWaitForSingleObject`
- **Callers (9 across corpus):** `schannel!wil::details::unique_storage<wil::details::resource_`, `schannel!MasterKeyExchangeInfo::Construct`, `schannel!CCipherMill::DeleteProviderList`, `schannel!CCipherMill::GetEccCurveType`, `schannel!CTls13Context::GetKeyLength`, `schannel!GetRsaKeyModulus`
- **Signature:** `std::int32_t CBNT_WINAPI SslFreeBuffer(void* baseAddress)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `baseAddress` | `void*` | `in` | `8/4B` | Pointer (`void*`) referencing base address storage. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`, `STATUS_BAD_TOKEN_TYPE`, `STATUS_NOT_IMPLEMENTED`, `STATUS_THREAD_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeSslFreeBuffer(nullptr);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslFreeObject`

**Kind:** `Function` | **Ordinal:** `143` | **RVA:** `0x6910` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/seccng/sslfreeobject)

Frees a key, hash, or provider object. In `ncrypt.dll`, it accepts 2 parameter(s) (`baseAddress`, `contextValue`); transitions via `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`); Dispatches `switch (hr)` across 14 case(s) (incl. `2`, `3`, `5`, `8`, `14`, `87`); Checks flag/bitmask branch(es): `hr & 0x1FFF0000`.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ntdll!RtlFreeHeap`, `ncrypt!DebugTraceError`, `ncrypt!UnloadProvider`, `ntdll!memset`, `ncrypt!MSCryptFree`, `ncrypt!WPP_SF_sDsd`, `ncrypt!DereferenceSslProvHandle`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (62 across corpus):** `schannel!CSessionCacheItem::~CSessionCacheItem`, `schannel!CSsl3TlsClientContext::~CSsl3TlsClientContext`, `schannel!CSslServerKey::~CSslServerKey`, `schannel!CTls13Context::~CTls13Context`, `schannel!CTls13ServerContext::~CTls13ServerContext`, `schannel!EphemeralKey::~EphemeralKey`
- **Signature:** `std::int32_t CBNT_WINAPI SslFreeObject(std::int32_t* baseAddress, std::uintptr_t contextValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `baseAddress` | `std::int32_t*` | `in, opt` | `8/4B` | Pointer (`std::int32_t*`) referencing base address storage. |
| 1 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_INVALID_HANDLE`, `S_OK`, `ERROR_ARITHMETIC_OVERFLOW`, `NTE_NOT_FOUND`, `NTE_PERM`, `NTE_NO_MEMORY`, `NTE_INVALID_PARAMETER`, `ERROR_DISK_FULL`, `NTE_BUFFER_TOO_SMALL`, `NTE_EXISTS`, `NTE_INTERNAL_ERROR`, `ERROR_INVALID_PASSWORDNAME`, `ERROR_CANCELLED`, `ERROR_INVALID_WINDOW_HANDLE`, `RO_E_CANNOT_ACTIVATE_UNIVERSAL_APPLICATION_SERVER`, `NTE_PROVIDER_DLL_FAIL`, `NTE_NOT_SUPPORTED`, `NTE_PROV_DLL_NOT_FOUND`, `NTE_BAD_SIGNATURE`, `STATUS_INVALID_HANDLE`, `STATUS_INVALID_IMAGE_FORMAT`, `STATUS_DLL_NOT_FOUND`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_NOT_SUPPORTED`
```cpp
std::int32_t baseAddressVal{};
const auto res = CbNt::Layers::NCrypt::InvokeSslFreeObject(&baseAddressVal, 0ULL);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslGenerateMasterKey`

**Kind:** `Function` | **Ordinal:** `144` | **RVA:** `0x41D0` | **CC:** `stdcall` | **x86 stack:** `44B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/seccng/sslgeneratemasterkey)

Computes the Secure Sockets Layer protocol (SSL) master secret key. In `ncrypt.dll`, it accepts 11 parameter(s) (`contextValue`, `outValue`, `contextValue2`, `context` (+7 more)); delegates to `ncrypt!ValidateSslKeyHandle`, `ncrypt!ValidateSslProvHandle`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ncrypt!ValidateSslKeyHandle`, `ncrypt!ValidateSslProvHandle`, `ncrypt!SafeAllocaAllocateFromHeap`, `ncrypt!NormalizeNteStatus`, `ncrypt!WPP_SF_sDsd`, `ncrypt!DebugTraceError`, `ncrypt!MSCryptFree`
- **Callers (4 across corpus):** `schannel!CSslContext::I_RsaGenerateClientExchangeValue`, `schannel!CSslContext::I_RsaGenerateEcdsaSignClientExchangeVal`, `schannel!MakeEccDhPskSessionKeysHelper`, `schannel!MakeRsaSessionKeysHelper`
- **Signature:** `std::int32_t CBNT_WINAPI SslGenerateMasterKey(std::uintptr_t contextValue, std::uint32_t* outValue, std::uintptr_t contextValue2, void* context, std::uint8_t* outputBytes, std::int32_t value, std::uintptr_t contextValue3, std::uintptr_t contextValue4, std::int32_t value2, std::uintptr_t contextValue5, std::int32_t value3)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 1 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 2 | `contextValue2` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value2. |
| 3 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 4 | `outputBytes` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output bytes on output. |
| 5 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 6 | `contextValue3` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value3. |
| 7 | `contextValue4` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value4. |
| 8 | `value2` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value2. |
| 9 | `contextValue5` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value5. |
| 10 | `value3` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value3. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_NO_MEMORY`, `NTE_INVALID_PARAMETER`, `NTE_INVALID_HANDLE`, `STATUS_DEVICE_PAPER_EMPTY`, `STATUS_WAIT_2`, `STATUS_LONGJUMP`
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::NCrypt::InvokeSslGenerateMasterKey(0ULL, &outValueVal, 0ULL, nullptr, nullptr, 0, 0ULL, 0ULL, 0, 0ULL, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslGeneratePreMasterKey`

**Kind:** `Function` | **Ordinal:** `145` | **RVA:** `0x1A020` | **CC:** `stdcall` | **x86 stack:** `40B`

Generates pre master key within the Schannel/CNG TLS; delegates to `ncrypt!ValidateSslProvHandle`, `ncrypt!DebugTraceError`, `ncrypt!SafeAllocaAllocateFromHeap`, `ncrypt!MSCryptFree`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ncrypt!ValidateSslProvHandle`, `ncrypt!DebugTraceError`, `ncrypt!SafeAllocaAllocateFromHeap`, `ncrypt!MSCryptFree`, `ncrypt!NormalizeNteStatus`
- **Callers (2 across corpus):** `schannel!CSslContext::I_RsaGenerateClientExchangeValue`, `schannel!CSslContext::I_RsaGenerateEcdsaSignClientExchangeVal`
- **Signature:** `std::int32_t CBNT_WINAPI SslGeneratePreMasterKey(std::uint32_t* outValue, std::uintptr_t contextValue, void* context, std::uint32_t flags, std::uint8_t* outputBytes, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::int32_t value, std::uintptr_t contextValue4, std::int32_t value2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 1 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 3 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 4 | `outputBytes` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output bytes on output. |
| 5 | `contextValue2` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value2. |
| 6 | `contextValue3` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value3. |
| 7 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 8 | `contextValue4` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value4. |
| 9 | `value2` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value2. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_INVALID_PARAMETER`, `NTE_NOT_SUPPORTED`, `STATUS_LONGJUMP`, `STATUS_WAIT_2`, `STATUS_DEVICE_PAPER_EMPTY`
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::NCrypt::InvokeSslGeneratePreMasterKey(&outValueVal, 0ULL, nullptr, 0U, nullptr, 0ULL, 0ULL, 0, 0ULL, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslGenerateSessionKeys`

**Kind:** `Function` | **Ordinal:** `146` | **RVA:** `0x4430` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/seccng/sslgeneratesessionkeys)

Generates a set of Secure Sockets Layer protocol (SSL) session keys.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ncrypt!ValidateSslProvHandle`, `ncrypt!ValidateSslKeyHandle`, `ncrypt!SafeAllocaAllocateFromHeap`, `ncrypt!NormalizeNteStatus`, `ncrypt!WPP_SF_sDsd`, `ncrypt!DebugTraceError`, `ncrypt!MSCryptFree`
- **Callers (2 across corpus):** `schannel!MakeEccDhPskSessionKeysHelper`, `schannel!CSslContext::MakeSessionKeys`
- **Signature:** `std::int32_t CBNT_WINAPI SslGenerateSessionKeys(std::uint32_t* outValue, std::uintptr_t contextValue, void* context, void* context2, std::uintptr_t contextValue2, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 1 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 3 | `context2` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context2 storage. |
| 4 | `contextValue2` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value2. |
| 5 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_INVALID_HANDLE`, `NTE_INVALID_PARAMETER`, `STATUS_LONGJUMP`, `STATUS_WAIT_2`, `STATUS_DEVICE_PAPER_EMPTY`
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::NCrypt::InvokeSslGenerateSessionKeys(&outValueVal, 0ULL, nullptr, nullptr, 0ULL, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslGetCipherSuitePRFHashAlgorithm`

**Kind:** `Function` | **Ordinal:** `147` | **RVA:** `0x4690` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/seccng/sslgetciphersuiteprfhashalgorithm)

Returns the Cryptography API: Next Generation (CNG) Algorithm Identifier of the hashing algorithm that is used for the Transport Layer Security protocol (TLS) pseudo-random function (PRF) for the input protocol, cipher suite, and key type.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ncrypt!ValidateSslProvHandle`, `ncrypt!WPP_SF_sDsd`, `ncrypt!NormalizeNteStatus`, `ncrypt!DebugTraceError`
- **Callers (3 across corpus):** `schannel!CTls13Context::GenerateClientHelloHash`, `schannel!CSsl3TlsContext::InitHandshakeHash`, `schannel!CTls13Context::PopulateSecTrafficSecret`
- **Signature:** `std::int32_t CBNT_WINAPI SslGetCipherSuitePRFHashAlgorithm(std::uintptr_t sslProvider, std::uint32_t protocol, std::uint32_t cipherSuite, std::uint32_t keyType, wchar_t* prfHashName, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `sslProvider` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying ssl provider. |
| 1 | `protocol` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying protocol. |
| 2 | `cipherSuite` | `std::uint32_t` | `in` | `4/4B` | Value parameter (`std::uint32_t`) specifying cipher suite. |
| 3 | `keyType` | `std::uint32_t` | `in, opt` | `4/4B` | Value parameter (`std::uint32_t`) specifying key type. |
| 4 | `prfHashName` | `wchar_t*` | `in` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for prf hash name. |
| 5 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_NOT_SUPPORTED`, `NTE_INVALID_PARAMETER`, `NTE_INVALID_HANDLE`, `STATUS_WAIT_2`, `STATUS_LONGJUMP`
```cpp
wchar_t prfHashNameBuf[64]{};
const auto res = CbNt::Layers::NCrypt::InvokeSslGetCipherSuitePRFHashAlgorithm(0ULL, 0U, 0U, 0U, prfHashNameBuf, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslGetKeyProperty`

**Kind:** `Function` | **Ordinal:** `148` | **RVA:** `0x12230` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/seccng/sslgetkeyproperty)

Retrieves the value of a named property for a Secure Sockets Layer protocol (SSL) provider key object.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ncrypt!WPP_SF_sDsd`, `ncrypt!NormalizeNteStatus`, `ncrypt!DebugTraceError`
- **Callers (3 across corpus):** `schannel!CTls13Context::GetKeyLength`, `schannel!GetRsaKeyModulus`, `schannel!CSslContext::I_RsaGenerateServerMasterKey`
- **Signature:** `std::int32_t CBNT_WINAPI SslGetKeyProperty(std::uintptr_t key, const wchar_t* propertyName, std::uint8_t** outProperty, std::uint32_t* outPropertyBytes, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `key` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying key. |
| 1 | `propertyName` | `const wchar_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying property name. |
| 2 | `outProperty` | `std::uint8_t**` | `out` | `8/4B` | Address of a pointer variable (`std::uint8_t**`) that receives the returned out property. |
| 3 | `outPropertyBytes` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out property bytes on output. |
| 4 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_INVALID_PARAMETER`, `NTE_INVALID_HANDLE`, `STATUS_LONGJUMP`, `STATUS_WAIT_2`
```cpp
std::uint8_t* outPropertyOut = nullptr;
std::uint32_t outPropertyBytesVal{};
const auto res = CbNt::Layers::NCrypt::InvokeSslGetKeyProperty(0ULL, L"", &outPropertyOut, &outPropertyBytesVal, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslGetProviderProperty`

**Kind:** `Function` | **Ordinal:** `149` | **RVA:** `0x1A1C0` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/seccng/sslgetproviderproperty)

Retrieves the value of a specified provider property. In `ncrypt.dll`, it accepts 6 parameter(s) (`outValue`, `contextValue`, `contextValue2`, `contextValue3` (+2 more)); delegates to `ncrypt!ValidateSslProvHandle`, `ncrypt!SafeAllocaAllocateFromHeap`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ncrypt!ValidateSslProvHandle`, `ncrypt!SafeAllocaAllocateFromHeap`, `ncrypt!DebugTraceError`, `ncrypt!MSCryptAddMemoryBuffer`, `ncrypt!MSCryptFree`, `ncrypt!NormalizeNteStatus`
- **Signature:** `std::int32_t CBNT_WINAPI SslGetProviderProperty(std::uint32_t* outValue, std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::int64_t* outInt64, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 1 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 2 | `contextValue2` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value2. |
| 3 | `contextValue3` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value3. |
| 4 | `outInt64` | `std::int64_t*` | `out` | `8/4B` | Pointer (`std::int64_t*`) to caller-supplied storage receiving out int64 on output. |
| 5 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_FAIL`, `NTE_INVALID_PARAMETER`, `STATUS_LONGJUMP`, `STATUS_DEVICE_PAPER_EMPTY`, `STATUS_WAIT_2`
```cpp
std::uint32_t outValueVal{};
std::int64_t outInt64Val{};
const auto res = CbNt::Layers::NCrypt::InvokeSslGetProviderProperty(&outValueVal, 0ULL, 0ULL, 0ULL, &outInt64Val, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslGetSessionTicketProtectionHeaderSize`

**Kind:** `Function` | **Ordinal:** `150` | **RVA:** `0x1A3A0` | **CC:** `stdcall` | **x86 stack:** `16B`

Retrieves session ticket protection header size within the Schannel/CNG TLS; delegates to `ncrypt!ValidateSslProvHandle`, `ncrypt!DebugTraceError`, `ncrypt!NormalizeNteStatus`.

- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 0 loop(s) across ~28 decompiled lines.
- **Direct Callees:** `ncrypt!ValidateSslProvHandle`, `ncrypt!DebugTraceError`, `ncrypt!NormalizeNteStatus`
- **Signature:** `std::int32_t CBNT_WINAPI SslGetSessionTicketProtectionHeaderSize(std::uintptr_t sslProvider, std::uintptr_t key, std::uint32_t* outHeaderBytes, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `sslProvider` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying ssl provider. |
| 1 | `key` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying key. |
| 2 | `outHeaderBytes` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out header bytes on output. |
| 3 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_NOT_SUPPORTED`
```cpp
std::uint32_t outHeaderBytesVal{};
const auto res = CbNt::Layers::NCrypt::InvokeSslGetSessionTicketProtectionHeaderSize(0ULL, 0ULL, &outHeaderBytesVal, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslHashHandshake`

**Kind:** `Function` | **Ordinal:** `151` | **RVA:** `0x7270` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/seccng/sslhashhandshake)

Returns a handle to the handshake hash. In `ncrypt.dll`, it accepts 5 parameter(s) (`sslProvider`, `handshakeHash`, `input`, `inputBytes` (+1 more)); delegates to `ncrypt!DebugTraceError`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Dispatches `switch (hr)` across 14 case(s) (incl. `2`, `3`, `5`, `8`, `14`, `87`); Checks flag/bitmask branch(es): `hr & 0x1FFF0000`.
- **Direct Callees:** `ncrypt!DebugTraceError`
- **Callers (6 across corpus):** `schannel!CTls13ClientHandshake::GenerateBinderEntry`, `schannel!CTls13Context::HashPostHandshakeMessage`, `schannel!CSsl3TlsContext::UpdateHandshakeHash`, `schannel!CTls13ClientContext::UpdateHandshakeHash`, `schannel!CTls13ServerContext::UpdateHandshakeHash`, `schannel!CTls13ServerContext::VerifyBinder`
- **Signature:** `std::int32_t CBNT_WINAPI SslHashHandshake(std::uintptr_t sslProvider, std::uintptr_t handshakeHash, const std::uint8_t* input, std::uint32_t inputBytes, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `sslProvider` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying ssl provider. |
| 1 | `handshakeHash` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying handshake hash. |
| 2 | `input` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying input input data. |
| 3 | `inputBytes` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of input bytes. |
| 4 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_INVALID_HANDLE`, `S_OK`, `ERROR_ARITHMETIC_OVERFLOW`, `NTE_NOT_FOUND`, `NTE_PERM`, `NTE_NO_MEMORY`, `NTE_INVALID_PARAMETER`, `ERROR_DISK_FULL`, `NTE_BUFFER_TOO_SMALL`, `NTE_EXISTS`, `NTE_NOT_SUPPORTED`, `NTE_INTERNAL_ERROR`, `NTE_PROV_DLL_NOT_FOUND`, `NTE_BAD_SIGNATURE`, `NTE_PROVIDER_DLL_FAIL`, `RO_E_CANNOT_ACTIVATE_UNIVERSAL_APPLICATION_SERVER`, `ERROR_INVALID_PASSWORDNAME`, `ERROR_CANCELLED`, `ERROR_INVALID_WINDOW_HANDLE`, `STATUS_INVALID_IMAGE_FORMAT`, `STATUS_DLL_NOT_FOUND`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_NOT_SUPPORTED`, `STATUS_INTERNAL_ERROR`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeSslHashHandshake(0ULL, 0ULL, nullptr, 0U, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslImportKey`

**Kind:** `Function` | **Ordinal:** `152` | **RVA:** `0x12030` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/seccng/sslimportkey)

Imports a key into the Secure Sockets Layer protocol (SSL) protocol provider.

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`); Dynamically allocates temporary or output heap memory.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ntdll!RtlAllocateHeap`, `ncrypt!NormalizeNteStatus`, `ncrypt!WPP_SF_sDsd`, `ncrypt!DebugTraceError`, `ncrypt!MSCryptFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (11 across corpus):** `schannel!EccKeyFactory::ConstructPeerPublicKey`, `schannel!HybridKeyFactory::ConstructPeerPublicKey`, `schannel!KemKeyFactory::ConstructPeerPublicKey`, `schannel!CSessionCacheServerItem::Deserialize`, `schannel!CSslSerializeHelper::DeserializeContextWorker`, `schannel!CSsl3TlsContext::DhImportPeerPublicKey`
- **Signature:** `std::int32_t CBNT_WINAPI SslImportKey(std::uintptr_t contextValue, std::uint64_t* outQword, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::uint8_t* outputBytes, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 1 | `outQword` | `std::uint64_t*` | `out` | `8/4B` | Pointer (`std::uint64_t*`) to caller-supplied storage receiving out qword on output. |
| 2 | `contextValue2` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value2. |
| 3 | `contextValue3` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value3. |
| 4 | `outputBytes` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output bytes on output. |
| 5 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_NO_MEMORY`, `NTE_INVALID_PARAMETER`, `NTE_INVALID_HANDLE`, `STATUS_DEVICE_PAPER_EMPTY`, `STATUS_WAIT_2`, `STATUS_LONGJUMP`, `STATUS_NO_MEMORY`, `STATUS_SUCCESS`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
std::uint64_t outQwordVal{};
const auto res = CbNt::Layers::NCrypt::InvokeSslImportKey(0ULL, &outQwordVal, 0ULL, 0ULL, nullptr, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslImportMasterKey`

**Kind:** `Function` | **Ordinal:** `153` | **RVA:** `0x14F60` | **CC:** `stdcall` | **x86 stack:** `36B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/seccng/sslimportmasterkey)

Performs a server-side Secure Sockets Layer protocol (SSL) key exchange operation.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ncrypt!ValidateSslProvHandle`, `ncrypt!ValidateSslKeyHandle`, `ncrypt!SafeAllocaAllocateFromHeap`, `ncrypt!NormalizeNteStatus`, `ncrypt!WPP_SF_sDsd`, `ncrypt!DebugTraceError`, `ncrypt!MSCryptFree`
- **Callers (2 across corpus):** `schannel!CSslContext::I_RsaGenerateEcdsaSignServerMasterKey`, `schannel!CSslContext::I_RsaGenerateServerMasterKey`
- **Signature:** `std::int32_t CBNT_WINAPI SslImportMasterKey(std::uint32_t* outValue, std::uintptr_t contextValue, void* context, std::uint32_t flags, std::uint8_t* outputBytes, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::int32_t value, std::int32_t value2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 1 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 3 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 4 | `outputBytes` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output bytes on output. |
| 5 | `contextValue2` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value2. |
| 6 | `contextValue3` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value3. |
| 7 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 8 | `value2` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value2. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_INVALID_PARAMETER`, `NTE_INVALID_HANDLE`, `STATUS_DEVICE_PAPER_EMPTY`, `STATUS_WAIT_2`, `STATUS_LONGJUMP`
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::NCrypt::InvokeSslImportMasterKey(&outValueVal, 0ULL, nullptr, 0U, nullptr, 0ULL, 0ULL, 0, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslIncrementProviderReferenceCount`

**Kind:** `Function` | **Ordinal:** `154` | **RVA:** `0x47F0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/seccng/sslincrementproviderreferencecount)

Increments the reference count to a Secure Sockets Layer protocol (SSL) provider instance.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ncrypt!ValidateSslProvHandle`, `ncrypt!DebugTraceError`
- **Callers (4 across corpus):** `schannel!CCipherSuiteInfo::CCipherSuiteInfo`, `schannel!CSslSerializeHelper::DeserializeContextWorker`, `schannel!CCipherMill::GetAProvider`, `schannel!CCipherMill::ReferenceProvider`
- **Signature:** `std::int32_t CBNT_WINAPI SslIncrementProviderReferenceCount(std::uint32_t* outValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `STATUS_INVALID_HANDLE`
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::NCrypt::InvokeSslIncrementProviderReferenceCount(&outValueVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslLookupCipherLengths`

**Kind:** `Function` | **Ordinal:** `155` | **RVA:** `0x67B0` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/seccng/ssllookupcipherlengths)

Returns an NCRYPT\_SSL\_CIPHER\_LENGTHS structure that contains the header and trailer lengths of the input protocol, cipher suite, and key type.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ncrypt!WPP_SF_sDsd`, `ncrypt!NormalizeNteStatus`, `ncrypt!DebugTraceError`
- **Callers (6 across corpus):** `schannel!CCipherMill::ChooseServerCipher`, `schannel!CSsl3TlsClientContext::DigestServerHello`, `schannel!QueryStreamSizes`, `schannel!CSslContext::SetCipherState`, `schannel!CCipherMill::SetServerHelloCipher`, `schannel!SpQueryStreamSizes`
- **Signature:** `std::int32_t CBNT_WINAPI SslLookupCipherLengths(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::uintptr_t contextValue4, std::uintptr_t contextValue5, std::uint32_t flags, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 1 | `contextValue2` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value2. |
| 2 | `contextValue3` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value3. |
| 3 | `contextValue4` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value4. |
| 4 | `contextValue5` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value5. |
| 5 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |
| 6 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_NOT_SUPPORTED`, `NTE_INVALID_PARAMETER`, `NTE_INVALID_HANDLE`, `STATUS_WAIT_2`, `STATUS_LONGJUMP`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeSslLookupCipherLengths(0ULL, 0ULL, 0ULL, 0ULL, 0ULL, 0U, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslLookupCipherSuiteInfo`

**Kind:** `Function` | **Ordinal:** `156` | **RVA:** `0x99A0` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/seccng/ssllookupciphersuiteinfo)

Retrieves the cipher suite information for a specified protocol, cipher suite, and key type set.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ncrypt!WPP_SF_sDsd`, `ncrypt!NormalizeNteStatus`
- **Callers (5 across corpus):** `schannel!QueryStreamSizes`, `schannel!SpQueryConnectionInfoEx`, `schannel!SpQueryKeyInfo`, `schannel!SpQueryStreamSizes`, `schannel!SpUserQueryContextAttributes`
- **Signature:** `std::int32_t CBNT_WINAPI SslLookupCipherSuiteInfo(std::uintptr_t contextValue, std::uintptr_t contextValue2, std::uintptr_t contextValue3, std::uintptr_t contextValue4, std::uintptr_t contextValue5, std::int32_t value)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 1 | `contextValue2` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value2. |
| 2 | `contextValue3` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value3. |
| 3 | `contextValue4` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value4. |
| 4 | `contextValue5` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value5. |
| 5 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_INVALID_HANDLE`, `STATUS_LONGJUMP`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeSslLookupCipherSuiteInfo(0ULL, 0ULL, 0ULL, 0ULL, 0ULL, 0);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslOpenPrivateKey`

**Kind:** `Function` | **Ordinal:** `157` | **RVA:** `0x15BD0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/seccng/sslopenprivatekey)

Opens a handle to a private key. In `ncrypt.dll`, it accepts 4 parameter(s) (`outValue`, `context`, `contextValue`, `flags`); delegates to `ncrypt!ValidateSslProvHandle`, `ncrypt!DebugTraceError`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ncrypt!ValidateSslProvHandle`, `ncrypt!DebugTraceError`, `ncrypt!SafeAllocaAllocateFromHeap`, `ncrypt!MSCryptFree`, `ncrypt!NormalizeNteStatus`
- **Callers (1 across corpus):** `schannel!CCipherMill::GetPrivateKeyFromProvider`
- **Signature:** `std::int32_t CBNT_WINAPI SslOpenPrivateKey(std::uint32_t* outValue, void* context, std::uintptr_t contextValue, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outValue` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving out value on output. |
| 1 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |
| 2 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |
| 3 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_INVALID_PARAMETER`, `STATUS_DEVICE_PAPER_EMPTY`, `STATUS_WAIT_2`, `STATUS_LONGJUMP`
```cpp
std::uint32_t outValueVal{};
const auto res = CbNt::Layers::NCrypt::InvokeSslOpenPrivateKey(&outValueVal, nullptr, 0ULL, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslOpenProvider`

**Kind:** `Function` | **Ordinal:** `158` | **RVA:** `0x2320` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/seccng/sslopenprovider)

Opens a handle to the specified Secure Sockets Layer protocol (SSL) protocol provider.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptResolveProviders`, `ncrypt!SafeAllocaAllocateFromHeap`, `ntdll!memset`, `ncrypt!LoadProviderEx`, `ncrypt!WPP_SF_sDsd`, `ncrypt!NormalizeNteStatus`, `ncrypt!MSCryptFree`, `ncrypt!DebugTraceError`, `ncrypt!UnloadProvider`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (2 across corpus):** `schannel!CreateCachedSslProv`, `schannel!CCipherMill::LoadProviderList`
- **Signature:** `std::int32_t CBNT_WINAPI SslOpenProvider(void** outPointer, const wchar_t* pszProvider, std::uintptr_t contextValue)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `outPointer` | `void**` | `out` | `8/4B` | Address of a pointer variable (`void**`) that receives the returned out pointer. |
| 1 | `pszProvider` | `const wchar_t*` | `in, opt` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying provider. |
| 2 | `contextValue` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying context value. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_NO_MEMORY`, `STATUS_REPARSE_GLOBAL`, `STATUS_ABANDONED`, `STATUS_INTERNAL_ERROR`, `STATUS_BUFFER_OVERFLOW`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`
```cpp
void* outPointerOut = nullptr;
const auto res = CbNt::Layers::NCrypt::InvokeSslOpenProvider(&outPointerOut, L"", 0ULL);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslProtectSessionTicket`

**Kind:** `Function` | **Ordinal:** `159` | **RVA:** `0x1A410` | **CC:** `stdcall` | **x86 stack:** `28B`

Changes protection for session ticket within the Schannel/CNG TLS; delegates to `ncrypt!ValidateSslProvHandle`, `ncrypt!ValidateSslKeyHandle`, `ncrypt!DebugTraceError`, `ncrypt!NormalizeNteStatus`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ncrypt!ValidateSslProvHandle`, `ncrypt!ValidateSslKeyHandle`, `ncrypt!DebugTraceError`, `ncrypt!NormalizeNteStatus`
- **Callers (1 across corpus):** `schannel!CTlsSessionTicketManager::ProtectSessionTicket`
- **Signature:** `std::int32_t CBNT_WINAPI SslProtectSessionTicket(std::uintptr_t sslProvider, std::uintptr_t key, const std::uint8_t* input, std::uint32_t inputBytes, std::uint8_t* output, std::uint32_t outputBytes, std::uint32_t* resultBytes)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `sslProvider` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying ssl provider. |
| 1 | `key` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying key. |
| 2 | `input` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying input input data. |
| 3 | `inputBytes` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of input bytes. |
| 4 | `output` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output on output. |
| 5 | `outputBytes` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of output bytes. |
| 6 | `resultBytes` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving result bytes on output. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_NOT_SUPPORTED`, `STATUS_LONGJUMP`
```cpp
std::uint32_t resultBytesVal{};
const auto res = CbNt::Layers::NCrypt::InvokeSslProtectSessionTicket(0ULL, 0ULL, nullptr, 0U, nullptr, 0U, &resultBytesVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslSignHash`

**Kind:** `Function` | **Ordinal:** `160` | **RVA:** `0x12C10` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/seccng/sslsignhash)

Signs a hash by using the specified private key. In `ncrypt.dll`, it accepts 8 parameter(s) (`sslProvider`, `privateKey`, `hashValue`, `hashValueBytes` (+4 more)); delegates to `ncrypt!WPP_SF_sDsd`, `ncrypt!NormalizeNteStatus`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ncrypt!WPP_SF_sDsd`, `ncrypt!NormalizeNteStatus`, `ncrypt!DebugTraceError`
- **Callers (7 across corpus):** `schannel!ComputeSignatureLength`, `schannel!CTls13Handshake<...>::GenerateCertVerifySignature`, `schannel!CSsl3TlsServerContext::RsaGenerateServerExchangeValu`, `schannel!SignDssParams`, `schannel!SignEcdsaParams`
- **Signature:** `std::int32_t CBNT_WINAPI SslSignHash(std::uintptr_t sslProvider, std::uintptr_t privateKey, const std::uint8_t* hashValue, std::uint32_t hashValueBytes, std::uint8_t* signature, std::uint32_t signatureBytes, std::uint32_t* resultBytes, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `sslProvider` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying ssl provider. |
| 1 | `privateKey` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying private key. |
| 2 | `hashValue` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying hash value input data. |
| 3 | `hashValueBytes` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of hash value bytes. |
| 4 | `signature` | `std::uint8_t*` | `in` | `8/4B` | Pointer (`std::uint8_t*`) referencing signature storage. |
| 5 | `signatureBytes` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of signature bytes. |
| 6 | `resultBytes` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving result bytes on output. |
| 7 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_INVALID_HANDLE`, `STATUS_LONGJUMP`
```cpp
std::uint32_t resultBytesVal{};
const auto res = CbNt::Layers::NCrypt::InvokeSslSignHash(0ULL, 0ULL, nullptr, 0U, nullptr, 0U, &resultBytesVal, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslUnprotectSessionTicket`

**Kind:** `Function` | **Ordinal:** `161` | **RVA:** `0x1A4D0` | **CC:** `stdcall` | **x86 stack:** `28B`

Removes protection from session ticket within the Schannel/CNG TLS; delegates to `ncrypt!ValidateSslProvHandle`, `ncrypt!ValidateSslKeyHandle`, `ncrypt!DebugTraceError`, `ncrypt!NormalizeNteStatus`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ncrypt!ValidateSslProvHandle`, `ncrypt!ValidateSslKeyHandle`, `ncrypt!DebugTraceError`, `ncrypt!NormalizeNteStatus`
- **Callers (1 across corpus):** `schannel!CTlsSessionTicketManager::UnprotectSessionTicket`
- **Signature:** `std::int32_t CBNT_WINAPI SslUnprotectSessionTicket(std::uintptr_t sslProvider, std::uintptr_t key, const std::uint8_t* input, std::uint32_t inputBytes, std::uint8_t* output, std::uint32_t outputBytes, std::uint32_t* resultBytes)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `sslProvider` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying ssl provider. |
| 1 | `key` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying key. |
| 2 | `input` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying input input data. |
| 3 | `inputBytes` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of input bytes. |
| 4 | `output` | `std::uint8_t*` | `out` | `8/4B` | Pointer (`std::uint8_t*`) to caller-supplied storage receiving output on output. |
| 5 | `outputBytes` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of output bytes. |
| 6 | `resultBytes` | `std::uint32_t*` | `out` | `8/4B` | Pointer (`std::uint32_t*`) to caller-supplied storage receiving result bytes on output. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `NTE_NOT_SUPPORTED`, `STATUS_LONGJUMP`
```cpp
std::uint32_t resultBytesVal{};
const auto res = CbNt::Layers::NCrypt::InvokeSslUnprotectSessionTicket(0ULL, 0ULL, nullptr, 0U, nullptr, 0U, &resultBytesVal);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```

### `ncrypt!SslVerifySignature`

**Kind:** `Function` | **Ordinal:** `162` | **RVA:** `0x1A590` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/seccng/sslverifysignature)

Verifies the specified signature by using the supplied hash and the public key.

- **Internal Behavior / Modes:** Executes 2 conditional branch(es) and 0 loop(s) across ~31 decompiled lines.
- **Direct Callees:** `ncrypt!ValidateSslProvHandle`, `ncrypt!DebugTraceError`, `ncrypt!ValidateSslKeyHandle`, `ncrypt!NormalizeNteStatus`
- **Signature:** `std::int32_t CBNT_WINAPI SslVerifySignature(std::uintptr_t sslProvider, std::uintptr_t publicKey, const std::uint8_t* hashValue, std::uint32_t hashValueBytes, const std::uint8_t* signature, std::uint32_t signatureBytes, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `sslProvider` | `std::uintptr_t` | `in` | `8/4B` | Value parameter (`std::uintptr_t`) specifying ssl provider. |
| 1 | `publicKey` | `std::uintptr_t` | `in, opt` | `8/4B` | Value parameter (`std::uintptr_t`) specifying public key. |
| 2 | `hashValue` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying hash value input data. |
| 3 | `hashValueBytes` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of hash value bytes. |
| 4 | `signature` | `const std::uint8_t*` | `in` | `8/4B` | Read-only pointer (`const std::uint8_t*`) supplying signature input data. |
| 5 | `signatureBytes` | `std::uint32_t` | `in` | `4/4B` | Count or size value (`std::uint32_t`) specifying the extent of signature bytes. |
| 6 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `HRESULT` / `SECURITY_STATUS` (`0` = `S_OK` / `ERROR_SUCCESS`; negative values indicate failure) or boolean/count per API convention.
- **Possible Error / Status Codes:** `STATUS_LONGJUMP`
```cpp
const auto res = CbNt::Layers::NCrypt::InvokeSslVerifySignature(0ULL, 0ULL, nullptr, 0U, nullptr, 0U, 0U);
if (res.has_value() && (*res >= 0)) { /* consume *res */ }
```
