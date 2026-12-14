# CBNT Tier 3 `bcrypt.dll` Reference (`BCryptExports.h` — `60` exports)

Bottom-up clean-room MSDN-style + Build `10.0.26340.10032` control-flow reference for every exported symbol in `bcrypt.dll` (`CbNt::Layers::BCrypt`).

**Total Documented Entries:** `60` | **Build:** `10.0.26340.10032` (x64 + WoW64 x86 ABI) | **Third-Party Headers:** `0`

---

### `bcrypt!BCryptAddContextFunction`

**Kind:** `Function` | **Ordinal:** `1` | **RVA:** `0x13AB0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptaddcontextfunction)

[ BCryptAddContextFunction is available for use in the operating systems specified in the Requirements section. It may be altered or unavailable in subsequent versions.] The BCryptAddContextFunction function adds a cryptographic function to the list of functions that are supported by an existing CNG context.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!ValidateTableId`, `bcrypt!ValidateInterfaceId`, `bcrypt!IoPack_Configuration_ParamBlock`, `bcrypt!SafeAllocaAllocateFromHeap`, `bcrypt!IoCallKernelDriver`, `bcrypt!WinErrorToNtStatus`, `bcrypt!BCryptFree`
- **Callers (2 across corpus):** `iphlpsvc!IpTlsStartClient`, `policymanagerprecheck!PolicyManager_PostApply`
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
const auto res = CbNt::Layers::BCrypt::InvokeBCryptAddContextFunction(0U, L"", 0U, L"", 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptAddContextFunctionProvider`

**Kind:** `Function` | **Ordinal:** `2` | **RVA:** `0x138F0` | **CC:** `stdcall` | **x86 stack:** `24B`

Routine `BCryptAddContextFunctionProvider` in the CNG cryptographic primitives library (`bcrypt.dll`) adds context function provider; invokes `bcrypt!ValidateTableId`, `bcrypt!ValidateInterfaceId`, `bcrypt!IoPack_Configuration_ParamBlock`; reports status codes such as `STATUS_SUCCESS` and returns NTSTATUS.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!ValidateTableId`, `bcrypt!ValidateInterfaceId`, `bcrypt!IoPack_Configuration_ParamBlock`, `bcrypt!SafeAllocaAllocateFromHeap`, `bcrypt!IoCallKernelDriver`, `bcrypt!WinErrorToNtStatus`, `bcrypt!BCryptFree`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptAddContextFunctionProvider(std::int32_t value, const std::uint16_t* inputWords, std::int32_t value2, std::uint16_t* outputWords, std::uint16_t* outputWords2, std::uint32_t flags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 1 | `inputWords` | `const std::uint16_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying input words. |
| 2 | `value2` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value2. |
| 3 | `outputWords` | `std::uint16_t*` | `out` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for output words. |
| 4 | `outputWords2` | `std::uint16_t*` | `out` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for output words2. |
| 5 | `flags` | `std::uint32_t` | `in` | `4/4B` | Bitmask or mode selector (`std::uint32_t`) controlling flags behavior. |

- **Returns:** `NTSTATUS` (check `>= 0` for success; negative `0xC000xxxx` values indicate failure).
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::BCrypt::InvokeBCryptAddContextFunctionProvider(0, nullptr, 0, nullptr, nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptCloseAlgorithmProvider`

**Kind:** `Function` | **Ordinal:** `3` | **RVA:** `0x5700` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptclosealgorithmprovider)

The BCryptCloseAlgorithmProvider function closes a CNG algorithm provider. Note: Callers targeting Windows 10 and later should consider using CNG Algorithm Pseudo-handles instead of opening and closing CNG algorithm providers. See remarks of the CNG Algorithm Pseudo-handle documentation for restrictions.

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`); Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `bcrypt!ValidateBaseAlgHandle`, `bcrypt!WPP_SF_sDsd`, `bcrypt!UnloadProvider`, `ntdll!RtlFreeHeap`, `bcrypt!WPP_SF_qD`, `bcrypt!DebugTraceError`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (832 across corpus):** `aadcloudap!CryptoHelper::DecryptWithSessionKey`, `aadcloudap!CryptoHelper::EncryptWithSessionKey`, `aadcloudap!CryptoHelper::HmacWithSessionKey`, `advapi32!CodeAuthzDeinitializeGlobals`, `advapi32!LsapCrDecryptDataWithAES`, `advapi32!LsapCrEncryptDataWithAES`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptCloseAlgorithmProvider(void* hAlgorithm, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hAlgorithm` | `void*` | `inout` | `8/4B` | A handle that represents the algorithm provider to close. This handle is obtained by calling the BCryptOpenAlgorithmProvider function. |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. No flags are defined for this function. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::BCrypt::InvokeBCryptCloseAlgorithmProvider(nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptConfigureContext`

**Kind:** `Function` | **Ordinal:** `4` | **RVA:** `0x18E90` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptconfigurecontext)

[ BCryptConfigureContext is available for use in the operating systems specified in the Requirements section. It may be altered or unavailable in subsequent versions.] The BCryptConfigureContext function sets the configuration information for an existing CNG context.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!ValidateTableId`, `bcrypt!IoPack_Configuration_ParamBlock`, `bcrypt!SafeAllocaAllocateFromHeap`, `bcrypt!IoCallKernelDriver`, `bcrypt!WinErrorToNtStatus`, `bcrypt!BCryptFree`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptConfigureContext(std::uint32_t dwTable, const wchar_t* pszContext, const void* pConfig)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwTable` | `std::uint32_t` | `in` | `4/4B` | Identifies the configuration table that the context exists in. This can be one of the following values. |
| 1 | `pszContext` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that contains the identifier of the context to set the configuration information for. |
| 2 | `pConfig` | `const void*` | `in` | `8/4B` | The address of a CRYPT_CONTEXT_CONFIG structure that contains the new context configuration information. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`
```cpp
const auto res = CbNt::Layers::BCrypt::InvokeBCryptConfigureContext(0U, L"", nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptConfigureContextFunction`

**Kind:** `Function` | **Ordinal:** `5` | **RVA:** `0x19010` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptconfigurecontextfunction)

[ BCryptConfigureContextFunction is available for use in the operating systems specified in the Requirements section. It may be altered or unavailable in subsequent versions.] The BCryptConfigureContextFunction function sets the configuration information for the cryptographic function of an existing CNG context.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!ValidateTableId`, `bcrypt!ValidateInterfaceId`, `bcrypt!IoPack_Configuration_ParamBlock`, `bcrypt!SafeAllocaAllocateFromHeap`, `bcrypt!IoCallKernelDriver`, `bcrypt!WinErrorToNtStatus`, `bcrypt!BCryptFree`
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
const auto res = CbNt::Layers::BCrypt::InvokeBCryptConfigureContextFunction(0U, L"", 0U, L"", nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptCreateContext`

**Kind:** `Function` | **Ordinal:** `6` | **RVA:** `0x13C50` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptcreatecontext)

[ BCryptCreateContext is available for use in the operating systems specified in the Requirements section. It may be altered or unavailable in subsequent versions.] The BCryptCreateContext function creates a new CNG configuration context.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!ValidateTableId`, `bcrypt!IoPack_Configuration_ParamBlock`, `bcrypt!SafeAllocaAllocateFromHeap`, `bcrypt!IoCallKernelDriver`, `bcrypt!WinErrorToNtStatus`, `bcrypt!BCryptFree`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptCreateContext(std::uint32_t dwTable, const wchar_t* pszContext, const void* pConfig)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwTable` | `std::uint32_t` | `in` | `4/4B` | Identifies the configuration table to create the context in. This can be one of the following values. |
| 1 | `pszContext` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that contains the identifier of the context to create. |
| 2 | `pConfig` | `const void*` | `in, opt` | `8/4B` | A pointer to a CRYPT_CONTEXT_CONFIG structure that contains additional configuration data for the new context. This parameter can be NULL if it is not needed. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`
```cpp
const auto res = CbNt::Layers::BCrypt::InvokeBCryptCreateContext(0U, L"", nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptCreateHash`

**Kind:** `Function` | **Ordinal:** `7` | **RVA:** `0x6170` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptcreatehash)

The BCryptCreateHash function is called to create a hash or Message Authentication Code (MAC) object.

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`); Dynamically allocates temporary or output heap memory.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `bcrypt!ValidateBaseAlgHandle`, `bcrypt!BCryptGetProperty`, `ntdll!RtlAllocateHeap`, `bcrypt!WPP_SF_sDsd`, `bcrypt!DebugTraceError`, `bcrypt!WPP_SF_qqqdqdD`, `ntdll!memmove`, `bcrypt!MSCryptFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (594 across corpus):** `aadcloudap!CryptoHelper::HmacWithSessionKey`, `advapi32!CodeAuthzpComputeImageHash`, `advapi32!LsapCrGenerateHMACWithSHA512`, `advapi32!LsapGenerateHMACWithSHA512`, `apmon!MobileCompat::MobileCompatTable::GenerateHash`, `appidapi!AiComputeImageHashWithOffset`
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
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_SUPPORTED`, `STATUS_NO_MEMORY`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`
```cpp
const auto res = CbNt::Layers::BCrypt::InvokeBCryptCreateHash(nullptr, nullptr, nullptr, 0U, nullptr, 0U, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptCreateMultiHash`

**Kind:** `Function` | **Ordinal:** `8` | **RVA:** `0x146C0` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptcreatemultihash)

The BCryptCreateMultiHash function creates a multi-hash state that allows for the parallel computation of multiple hash operations.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `bcrypt!ValidateBaseAlgHandle`, `bcrypt!DebugTraceError`, `bcrypt!AllocateMultiObjectBuffer`, `bcrypt!MSCryptFree`
- **Callers (1 across corpus):** `woftasks!sub_180001F18`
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
const auto res = CbNt::Layers::BCrypt::InvokeBCryptCreateMultiHash(nullptr, nullptr, 0U, nullptr, 0U, nullptr, 0U, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptDecapsulate`

**Kind:** `Function` | **Ordinal:** `9` | **RVA:** `0x148D0` | **CC:** `stdcall` | **Min Build:** `26340` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptdecapsulate)

Performs the Decapsulation operation of a KEM algorithm, decrypting a ciphertext and returning the shared secret key.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!WPP_SF_qqDqDqD`, `bcrypt!ValidateBaseKeyHandle`, `bcrypt!DebugTraceError`
- **Callers (1 across corpus):** `ncryptprov!BCryptDecapsulate_0`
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

- **Returns:** `NTSTATUS` (check `>= 0` for success; negative `0xC000xxxx` values indicate failure).
- **Possible Error / Status Codes:** `STATUS_NOT_SUPPORTED`, `STATUS_INVALID_HANDLE`
```cpp
std::uint32_t pcbSecretKeyVal{};
const auto res = CbNt::Layers::BCrypt::InvokeBCryptDecapsulate(nullptr, nullptr, 0U, nullptr, 0U, &pcbSecretKeyVal, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptDecrypt`

**Kind:** `Function` | **Ordinal:** `10` | **RVA:** `0xF570` | **CC:** `stdcall` | **x86 stack:** `40B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptdecrypt)

The BCryptDecrypt function decrypts a block of data. In `bcrypt.dll`, it accepts 10 parameter(s) (`hKey`, `pbInput`, `cbInput`, `pPaddingInfo` (+6 more)); delegates to `bcrypt!DebugTraceError`, `bcrypt!WPP_SF_sDsd`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!DebugTraceError`, `bcrypt!WPP_SF_sDsd`, `bcrypt!SymCryptWipeAsm`, `bcrypt!WPP_SF_qqqdqdqD`, `bcrypt!ShouldRouterPadEncryption`, `bcrypt!SymCryptRoundUpPow2Sizet`, `bcrypt!VerifyStackAvailable`, `bcrypt!CheckEncryptionPadding`, `bcrypt!_tlgCreate1Sz_wchar_t`, `bcrypt!_tlgWriteTransfer_EtwEventWriteTransfer`
- **Callers (151 across corpus):** `aadcloudap!CryptoHelper::DecryptWithSessionKey`, `adpsvc!sub_1800B6210`, `advapi32!LsapCrDecryptDataWithAES`, `appxpackaging!EncryptDecryptChunk`, `bderepair!FveAesCbcDecrypt`, `bderepair!FveAesCbcDecryptSectorsPageIsolation`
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
const auto res = CbNt::Layers::BCrypt::InvokeBCryptDecrypt(nullptr, nullptr, 0U, nullptr, nullptr, 0U, nullptr, 0U, &pcbResultVal, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptDeleteContext`

**Kind:** `Function` | **Ordinal:** `11` | **RVA:** `0x191B0` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptdeletecontext)

[ BCryptDeleteContext is available for use in the operating systems specified in the Requirements section. It may be altered or unavailable in subsequent versions.] The BCryptDeleteContext function deletes an existing CNG configuration context.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!ValidateTableId`, `bcrypt!IoPack_Configuration_ParamBlock`, `bcrypt!SafeAllocaAllocateFromHeap`, `bcrypt!IoCallKernelDriver`, `bcrypt!WinErrorToNtStatus`, `bcrypt!BCryptFree`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptDeleteContext(std::uint32_t dwTable, const wchar_t* pszContext)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwTable` | `std::uint32_t` | `in` | `4/4B` | Identifies the configuration table to delete the context from. This can be one of the following values. |
| 1 | `pszContext` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that contains the identifier of the context to delete. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`
```cpp
const auto res = CbNt::Layers::BCrypt::InvokeBCryptDeleteContext(0U, L"");
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptDeriveKey`

**Kind:** `Function` | **Ordinal:** `12` | **RVA:** `0xE130` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptderivekey)

The BCryptDeriveKey function derives a key from a BCRYPT_SECRET_HANDLE. This is typically done as part of a secret agreement procedure. For key derivation from a secret directly provided by the caller, see BCryptKeyDerivation.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!DebugTraceError`, `bcrypt!WPP_SF_sDsd`, `bcrypt!MSCryptFree`, `bcrypt!_ProcessBufferDescParameters`, `bcrypt!WPP_SF_qSqqDqD`
- **Callers (27 across corpus):** `cdp!shared::AsymmetricKey::SecretExchange`, `crypt32!I_CNGDefaultEccCmsSharedInfoKDF`, `dssenh!PerformBCryptSecretAgreement`, `efscore!EfsxStreamDeriveKekB`, `fveapi!CFveApiBase::DeriveIntermediateKeySecretAgreement`, `hmkd!CryptDeriveKeyECDH`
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
const auto res = CbNt::Layers::BCrypt::InvokeBCryptDeriveKey(nullptr, L"", nullptr, nullptr, 0U, &pcbResultVal, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptDeriveKeyCapi`

**Kind:** `Function` | **Ordinal:** `13` | **RVA:** `0x2570` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptderivekeycapi)

The BCryptDeriveKeyCapi function derives a key from a hash value. This function is provided as a helper function to assist in migrating legacy Cryptography API (CAPI)–based applications to use Cryptography API: Next Generation (CNG).

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptGetProperty`, `bcrypt!WPP_SF_qqqdD`, `bcrypt!VerifyStackAvailable`, `bcrypt!BCryptFinishHash`, `ntdll!memmove`, `bcrypt!WPP_SF_sDsd`, `ntdll!memset`, `bcrypt!BCryptCreateHash`, `bcrypt!BCryptHashData`, `bcrypt!DebugTraceError`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `dpapisrv!FMyDeriveBCryptKey`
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
const auto res = CbNt::Layers::BCrypt::InvokeBCryptDeriveKeyCapi(nullptr, nullptr, nullptr, 0U, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptDeriveKeyPBKDF2`

**Kind:** `Function` | **Ordinal:** `14` | **RVA:** `0x3C00` | **CC:** `stdcall` | **x86 stack:** `40B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptderivekeypbkdf2)

The BCryptDeriveKeyPBKDF2 function derives a key from a hash value by using the PBKDF2 key derivation algorithm as defined by RFC 2898 .

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptGetProperty`, `bcrypt!WPP_SF_sDsd`, `ntdll!memmove`, `bcrypt!VerifyStackAvailable`, `bcrypt!GetPBKDF2Block`, `bcrypt!DebugTraceError`
- **Callers (19 across corpus):** `archiveint!pbkdf2_sha1`, `bderepair!FvepComputeKeyPBKDF2`, `cloudap!DeriveKeyFromSecret`, `crypt32!_pfx_pbes2KeyInit`, `cryptdll!PBKDF2`, `fveapi!FvepComputeKeyPBKDF2`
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
const auto res = CbNt::Layers::BCrypt::InvokeBCryptDeriveKeyPBKDF2(nullptr, nullptr, 0U, nullptr, 0U, 0ULL, nullptr, 0U, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptDestroyHash`

**Kind:** `Function` | **Ordinal:** `15` | **RVA:** `0x69D0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptdestroyhash)

The BCryptDestroyHash function destroys a hash or Message Authentication Code (MAC) object.

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`); Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `bcrypt!DebugTraceError`, `ntdll!RtlFreeHeap`, `bcrypt!WPP_SF_sDsd`, `bcrypt!UnloadProvider`, `bcrypt!WPP_SF_q`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (712 across corpus):** `aadcloudap!CryptoHelper::HmacWithSessionKey`, `advapi32!CodeAuthzpComputeImageHash`, `advapi32!LsapCrGenerateHMACWithSHA512`, `advapi32!LsapGenerateHMACWithSHA512`, `apmon!MobileCompat::MobileCompatTable::GenerateHash`, `appidapi!AipDestroyHash`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptDestroyHash(void* hHash)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hHash` | `void*` | `inout` | `8/4B` | The handle of the hash or MAC object to destroy. This handle is obtained by using the BCryptCreateHash function. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following: | Return code | Description | |-------------|-------------| | STATUS_SUCCESS | The function was successful.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::BCrypt::InvokeBCryptDestroyHash(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptDestroyKey`

**Kind:** `Function` | **Ordinal:** `16` | **RVA:** `0xC450` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptdestroykey)

The BCryptDestroyKey function destroys a key. In `bcrypt.dll`, it accepts 1 parameter(s) (`hKey`); delegates to `bcrypt!DebugTraceError`, `bcrypt!BCryptFree`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!DebugTraceError`, `bcrypt!BCryptFree`, `bcrypt!MSCryptFree`, `bcrypt!DecrementReferenceCount`, `bcrypt!WPP_SF_sDsd`, `bcrypt!WPP_SF_q`
- **Callers (644 across corpus):** `aadcloudap!CryptoHelper::DecryptWithSessionKey`, `aadcloudap!CryptoHelper::EncryptWithSessionKey`, `aadcloudap!CryptoHelper::ExportCertificateNCryptPublicKey`, `aadcloudap!GetCertificatePublicKeyHash`, `adpsvc!sub_180042E20`, `adpsvc!sub_180057D04`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptDestroyKey(void* hKey)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hKey` | `void*` | `inout` | `8/4B` | The handle of the key to destroy. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::BCrypt::InvokeBCryptDestroyKey(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptDestroySecret`

**Kind:** `Function` | **Ordinal:** `17` | **RVA:** `0xC2E0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptdestroysecret)

The BCryptDestroySecret function destroys a secret agreement handle that was created by using the BCryptSecretAgreement function.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!WPP_SF_sDsd`, `ntdll!memset`, `bcrypt!BCryptFree`, `bcrypt!DecrementReferenceCount`, `bcrypt!WPP_SF_q`, `bcrypt!DebugTraceError`
- **Callers (28 across corpus):** `cdp!wil::details::unique_storage<wil::details::resource_`, `crypt32!ICM_CNGDefaultExportKeyAgree`, `dssenh!PerformBCryptSecretAgreement`, `efscore!EfsxStreamDeriveKekB`, `fveapi!CFveApiBase::DeriveIntermediateKeySecretAgreement`, `fveapi!`CFveApiBase::DeriveIntermediateKeySecretAgreement':`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptDestroySecret(void* hSecret)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hSecret` | `void*` | `in` | `8/4B` | The BCRYPT_SECRET_HANDLE to be destroyed. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_HANDLE`
```cpp
const auto res = CbNt::Layers::BCrypt::InvokeBCryptDestroySecret(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptDuplicateHash`

**Kind:** `Function` | **Ordinal:** `18` | **RVA:** `0x72D0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptduplicatehash)

The BCryptDuplicateHash function duplicates an existing hash or Message Authentication Code (MAC) object. The duplicate object contains all state and data contained in the original object at the point of duplication.

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`); Dynamically allocates temporary or output heap memory.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `bcrypt!WPP_SF_sDsd`, `bcrypt!WPP_SF_qqqdD`, `bcrypt!BCryptGetProperty`, `ntdll!RtlAllocateHeap`, `bcrypt!MSCryptFree`, `bcrypt!DebugTraceError`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (14 across corpus):** `codeintegrityaggregator!Microsoft::Diagnostics::WintrustAggregation::Populat`, `dssenh!DuplicateHash`, `lsasrv!LoopbackLibrary::BeginTracking`, `lsasrv!LoopbackLibrary::FinishHash`, `ncryptsslp!SPSslComputeFinishedHash`, `ncryptsslp!SPSslComputeSessionHash`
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
const auto res = CbNt::Layers::BCrypt::InvokeBCryptDuplicateHash(nullptr, nullptr, nullptr, 0U, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptDuplicateKey`

**Kind:** `Function` | **Ordinal:** `19` | **RVA:** `0x2CE0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptduplicatekey)

The BCryptDuplicateKey function creates a duplicate of a symmetric key .

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `bcrypt!ValidateBaseKeyHandle`, `bcrypt!AllocateObjectBuffer`, `bcrypt!WPP_SF_sDsd`, `bcrypt!WPP_SF_qqqdD`, `bcrypt!DebugTraceError`, `bcrypt!MSCryptFree`
- **Callers (10 across corpus):** `adpsvc!sub_180057D04`, `dssenh!DuplicateKey`, `efscore!EfsxStreamFileKeyDupWithNewIV`, `hmkd!AES_encrypt`, `microsoft.data.usageandqualityinsights!loadCodecBCryptKey`, `msv1_0!SspEncryptBuffer`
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
const auto res = CbNt::Layers::BCrypt::InvokeBCryptDuplicateKey(nullptr, nullptr, nullptr, 0U, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptEncapsulate`

**Kind:** `Function` | **Ordinal:** `20` | **RVA:** `0x14A00` | **CC:** `stdcall` | **Min Build:** `26340` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptencapsulate)

Uses a key encapsulation mechanism (KEM) to generate a shared secret key and encrypt it to produce a KEM ciphertext.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!WPP_SF_qqDqqDqD`, `bcrypt!ValidateBaseKeyHandle`, `bcrypt!DebugTraceError`
- **Callers (3 across corpus):** `crypt32!ICM_FillOssKemRecipientInfo`, `ncryptprov!BCryptEncapsulate_0`, `ncryptprov!SPCryptEncapsulate`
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

- **Returns:** `NTSTATUS` (check `>= 0` for success; negative `0xC000xxxx` values indicate failure).
- **Possible Error / Status Codes:** `STATUS_NOT_SUPPORTED`, `STATUS_INVALID_HANDLE`
```cpp
std::uint32_t pcbSecretKeyVal{};
std::uint32_t pcbCipherTextVal{};
const auto res = CbNt::Layers::BCrypt::InvokeBCryptEncapsulate(nullptr, nullptr, 0U, &pcbSecretKeyVal, nullptr, 0U, &pcbCipherTextVal, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptEncrypt`

**Kind:** `Function` | **Ordinal:** `21` | **RVA:** `0x4A60` | **CC:** `stdcall` | **x86 stack:** `40B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptencrypt)

The BCryptEncrypt function encrypts a block of data. In `bcrypt.dll`, it accepts 10 parameter(s) (`hKey`, `pbInput`, `cbInput`, `pPaddingInfo` (+6 more)); delegates to `bcrypt!DebugTraceError`, `bcrypt!WPP_SF_sDsd`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!DebugTraceError`, `bcrypt!WPP_SF_sDsd`, `bcrypt!WPP_SF_qqqdqdqD`, `bcrypt!BCryptGetProperty`, `bcrypt!VerifyStackAvailable`, `bcrypt!ApplyEncryptionPadding`
- **Callers (219 across corpus):** `aadcloudap!CryptoHelper::EncryptWithSessionKey`, `adpsvc!sub_1800B6210`, `advapi32!LsapCrEncryptDataWithAES`, `advapi32!LsapEncryptAuthInfo`, `advapi32!LsapEncryptDataWithAES`, `appxpackaging!EncryptDecryptChunk`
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
const auto res = CbNt::Layers::BCrypt::InvokeBCryptEncrypt(nullptr, nullptr, 0U, nullptr, nullptr, 0U, nullptr, 0U, &pcbResultVal, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptEnumAlgorithms`

**Kind:** `Function` | **Ordinal:** `22` | **RVA:** `0xFC10` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptenumalgorithms)

The BCryptEnumAlgorithms function gets a list of the registered algorithm identifiers.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!WPP_SF_sDsd`, `bcrypt!BCryptResolveProviders`, `bcrypt!SafeAllocaAllocateFromHeap`, `ntdll!memmove`, `bcrypt!WPP_SF_DqqD`, `bcrypt!MSCryptFree`, `bcrypt!DebugTraceError`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (4 across corpus):** `certca!myBCEnumAlgorithms`, `certcli!myBCEnumAlgorithms`, `certenroll!myBCEnumAlgorithms`, `certenroll!CertEnroll::CCspAlgorithms::s_CreateFromCommonAlgori`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptEnumAlgorithms(std::uint32_t dwAlgOperations, std::uint32_t* pAlgCount, void** ppAlgList, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `dwAlgOperations` | `std::uint32_t` | `in` | `4/4B` | A value that specifies the algorithm operation types to include in the enumeration. This can be a combination of one or more of the following values. |
| 1 | `pAlgCount` | `std::uint32_t*` | `out` | `8/4B` | A pointer to a ULONG variable to receive the number of elements in the ppAlgList array. |
| 2 | `ppAlgList` | `void**` | `out` | `8/4B` | The address of a BCRYPT_ALGORITHM_IDENTIFIER structure pointer to receive the array of registered algorithm identifiers. This pointer must be passed to the BCryptFreeBuffer function when it is no longer needed. |
| 3 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. No flags are defined for this function. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_NOT_FOUND`, `STATUS_REPARSE_GLOBAL`, `STATUS_ABANDONED`, `STATUS_INTERNAL_ERROR`, `STATUS_BUFFER_OVERFLOW`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`
```cpp
std::uint32_t pAlgCountVal{};
void* ppAlgListOut = nullptr;
const auto res = CbNt::Layers::BCrypt::InvokeBCryptEnumAlgorithms(0U, &pAlgCountVal, &ppAlgListOut, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptEnumContextFunctionProviders`

**Kind:** `Function` | **Ordinal:** `23` | **RVA:** `0xAF10` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptenumcontextfunctionproviders)

The BCryptEnumContextFunctionProviders function obtains the providers for the cryptographic functions for a context in the specified configuration table.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!ValidateTableId`, `bcrypt!WinErrorToNtStatus`, `bcrypt!IoPack_Configuration_ParamBlock`, `bcrypt!SafeAllocaAllocateFromHeap`, `bcrypt!IoCallKernelDriverQueryLoop`, `bcrypt!IoUnpack_ContextFunctionProviders`, `bcrypt!BCryptFree`
- **Callers (2 across corpus):** `schannel!CCipherSuiteInfo::CCipherSuiteInfo`, `schannel!CCipherMill::LoadCipherTables`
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
const auto res = CbNt::Layers::BCrypt::InvokeBCryptEnumContextFunctionProviders(0U, L"", 0U, L"", &pcbBufferVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptEnumContextFunctions`

**Kind:** `Function` | **Ordinal:** `24` | **RVA:** `0x13300` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptenumcontextfunctions)

The BCryptEnumContextFunctions function obtains the cryptographic functions for a context in the specified configuration table.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!ValidateTableId`, `bcrypt!ValidateInterfaceId`, `bcrypt!IoPack_Configuration_ParamBlock`, `bcrypt!SafeAllocaAllocateFromHeap`, `bcrypt!WinErrorToNtStatus`, `bcrypt!BCryptFree`, `bcrypt!IoCallKernelDriverQueryLoop`, `bcrypt!IoUnpack_SG_SzStringArray`
- **Callers (2 across corpus):** `policymanagerprecheck!PolicyManager_PostApply`, `schannel!CCipherMill::LoadCipherTables`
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
const auto res = CbNt::Layers::BCrypt::InvokeBCryptEnumContextFunctions(0U, L"", 0U, &pcbBufferVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptEnumContexts`

**Kind:** `Function` | **Ordinal:** `25` | **RVA:** `0x19330` | **CC:** `stdcall` | **x86 stack:** `12B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptenumcontexts)

[ BCryptEnumContexts is available for use in the operating systems specified in the Requirements section. It may be altered or unavailable in subsequent versions.] The BCryptEnumContexts function obtains the identifiers of the contexts in the specified configuration table.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!ValidateTableId`, `bcrypt!IoPack_Configuration_ParamBlock`, `bcrypt!SafeAllocaAllocateFromHeap`, `bcrypt!IoCallKernelDriverQueryLoop`, `bcrypt!IoUnpack_SG_SzStringArray`, `bcrypt!BCryptFree`, `bcrypt!WinErrorToNtStatus`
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
const auto res = CbNt::Layers::BCrypt::InvokeBCryptEnumContexts(0U, &pcbBufferVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptEnumProviders`

**Kind:** `Function` | **Ordinal:** `26` | **RVA:** `0x14B40` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptenumproviders)

The BCryptEnumProviders function obtains all of the CNG providers that support a specified algorithm.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!WPP_SF_SqqD`, `bcrypt!BCryptResolveProviders`, `bcrypt!VerifyStackAvailable`, `bcrypt!SafeAllocaAllocateFromHeap`, `ntdll!memmove`, `bcrypt!DebugTraceError`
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
const auto res = CbNt::Layers::BCrypt::InvokeBCryptEnumProviders(L"", &pImplCountVal, &ppImplListOut, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptEnumRegisteredProviders`

**Kind:** `Function` | **Ordinal:** `27` | **RVA:** `0x19540` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptenumregisteredproviders)

The BCryptEnumRegisteredProviders function retrieves information about the registered providers.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!IoCallKernelDriverQueryLoop`, `bcrypt!IoUnpack_SG_SzStringArray`, `bcrypt!BCryptFree`, `bcrypt!WinErrorToNtStatus`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptEnumRegisteredProviders(std::uint32_t* pcbBuffer, void* ppBuffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pcbBuffer` | `std::uint32_t*` | `inout` | `8/4B` | A pointer to a ULONG value that, on entry, contains the size, in bytes, of the buffer pointed to by the ppBuffer parameter. |
| 1 | `ppBuffer` | `void*` | `inout` | `8/4B` | A pointer to a buffer pointer that receives a CRYPT_PROVIDERS structure and other data that describes the collection of registered providers. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_INVALID_PARAMETER`, `STATUS_PRIMARY_TRANSPORT_CONNECT_FAILED`, `STATUS_WAIT_1`
```cpp
std::uint32_t pcbBufferVal{};
const auto res = CbNt::Layers::BCrypt::InvokeBCryptEnumRegisteredProviders(&pcbBufferVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptExportKey`

**Kind:** `Function` | **Ordinal:** `28` | **RVA:** `0x30A0` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptexportkey)

The BCryptExportKey function exports a key to a memory BLOB that can be persisted for later use.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!ValidateBaseKeyHandle`, `ntdll!wcscmp`, `bcrypt!WPP_SF_sDsd`, `bcrypt!ExportLegacyRsaKey`, `bcrypt!DebugTraceError`, `bcrypt!WPP_SF_qqSqdqD`, `bcrypt!ExportFullRsaKey`, `bcrypt!RouterAesKeyWrap`, `bcrypt!ExportLegacyDhKey`, `bcrypt!ExportLegacyDsaKey`
- **Callers (141 across corpus):** `aadcloudap!CryptoHelper::ExportCertificateNCryptPublicKey`, `aadcloudap!GetCertificatePublicKeyHash`, `cdp!shared::SymmetricKey::ExportKeyInfo`, `cdp!shared::EcAsymmetricKey::ExportPrivateKeyInfo`, `cdp!shared::RsaAsymmetricKey::ExportPrivateKeyInfo`, `cdp!shared::EcAsymmetricKey::ExportPublicKeyInfo`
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
const auto res = CbNt::Layers::BCrypt::InvokeBCryptExportKey(nullptr, nullptr, L"", nullptr, 0U, &pcbResultVal, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptFinalizeKeyPair`

**Kind:** `Function` | **Ordinal:** `29` | **RVA:** `0x2F60` | **CC:** `stdcall` | **x86 stack:** `8B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptfinalizekeypair)

The BCryptFinalizeKeyPair function completes a public/private key pair . The key cannot be used until this function has been called. After this function has been called, the BCryptSetProperty function can no longer be used for this key.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!ValidateBaseKeyHandle`, `bcrypt!WPP_SF_sDsd`, `bcrypt!WPP_SF_qD`, `bcrypt!DebugTraceError`
- **Callers (50 across corpus):** `cdp!shared::AsymmetricKey::Generate`, `cloudap!KerbGenerateECDHKey`, `crypt32!ICM_CNGGenerateEphemeralECDHKey`, `cryptowinrt!Windows::Security::Cryptography::Core::CAsymmetricKe`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptFinalizeKeyPair(void* hKey, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hKey` | `void*` | `inout` | `8/4B` | The handle of the key to complete. This handle is obtained by calling the BCryptGenerateKeyPair function. |
| 1 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. No flags are currently defined, so this parameter should be zero. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_SUPPORTED`
```cpp
const auto res = CbNt::Layers::BCrypt::InvokeBCryptFinalizeKeyPair(nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptFinishHash`

**Kind:** `Function` | **Ordinal:** `30` | **RVA:** `0x4710` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptfinishhash)

The BCryptFinishHash function retrieves the hash or Message Authentication Code (MAC) value for the data accumulated from prior calls to BCryptHashData.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!WPP_SF_sDsd`, `bcrypt!WPP_SF_qqdD`, `bcrypt!DebugTraceError`
- **Callers (596 across corpus):** `aadcloudap!CryptoHelper::HmacWithSessionKey`, `advapi32!CodeAuthzpComputeImageHash`, `advapi32!LsapCrGenerateHMACWithSHA512`, `advapi32!LsapGenerateHMACWithSHA512`, `apmon!MobileCompat::MobileCompatTable::GenerateHash`, `appidapi!AiComputeImageHashWithOffset`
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
const auto res = CbNt::Layers::BCrypt::InvokeBCryptFinishHash(nullptr, nullptr, 0U, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptFreeBuffer`

**Kind:** `Function` | **Ordinal:** `31` | **RVA:** `0x9B60` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptfreebuffer)

The BCryptFreeBuffer function is used to free memory that was allocated by one of the CNG functions.

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!WPP_SF_q`, `ntdll!RtlFreeHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (16 across corpus):** `bcrypt!BCryptOpenAlgorithmProvider`, `bcrypt!OpenSystemPreferredAlgorithmProvider`, `certca!myCngConfigEnumAlgorithms`, `certcli!GetHashList`, `certenroll!GetHashList`, `certenroll!myCngConfigEnumAlgorithms`
- **Signature:** `void CBNT_WINAPI BCryptFreeBuffer(void* pvBuffer)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pvBuffer` | `void*` | `in` | `8/4B` | A pointer to the memory buffer to be freed. |

- **Returns:** None (`void`); does not return a status value.
- **Possible Error / Status Codes:** `STATUS_INVALID_PARAMETER`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`
```cpp
if (auto res = CbNt::Layers::BCrypt::InvokeBCryptFreeBuffer(nullptr); !res.has_value()) { /* handle load error */ }
```

### `bcrypt!BCryptGenRandom`

**Kind:** `Function` | **Ordinal:** `32` | **RVA:** `0x6F60` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptgenrandom)

The BCryptGenRandom function generates a random number. In `bcrypt.dll`, it accepts 4 parameter(s) (`hAlgorithm`, `pbBuffer`, `cbBuffer`, `dwFlags`); transitions via `NtReleaseSemaphore`, `NtRaiseException`; returns `std::int32_t`.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!ValidateBaseAlgHandle`, `bcrypt!WPP_SF_sDsd`, `bcrypt!BCryptGenRandom`, `ntdll!RtlReleaseResource`, `bcrypt!GetSystemPreferredRngHandle`, `bcrypt!WPP_SF_qqdD`, `bcrypt!GetTrustedEnvironment`, `bcrypt!DebugTraceError`
- **Syscall Reach:** `NtReleaseSemaphore`, `NtRaiseException`
- **Callers (370 across corpus):** `adpsvc!sub_180033D90`, `adpsvc!sub_1800B6210`, `advapi32!LsapClientEncryptRPCUnicodeStringAes`, `advapi32!LsapEncryptAuthInfo`, `advapi32!LsapEncryptAuthInfoAes`, `appinfo!sub_18001F74C`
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
const auto res = CbNt::Layers::BCrypt::InvokeBCryptGenRandom(nullptr, nullptr, 0U, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptGenerateKeyPair`

**Kind:** `Function` | **Ordinal:** `33` | **RVA:** `0x9E90` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptgeneratekeypair)

The BCryptGenerateKeyPair function creates an empty public/private key pair. After you create a key by using this function, you can use the BCryptSetProperty function to set its properties; however, the key cannot be used until the BCryptFinalizeKeyPair function is called.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `bcrypt!ValidateBaseAlgHandle`, `bcrypt!SafeAllocaAllocateFromHeap`, `bcrypt!WPP_SF_sDsd`, `bcrypt!WPP_SF_qqdD`, `bcrypt!DebugTraceError`, `bcrypt!MSCryptFree`
- **Callers (48 across corpus):** `cdp!shared::AsymmetricKey::Generate`, `cloudap!KerbGenerateECDHKey`, `crypt32!ICM_CNGGenerateEphemeralECDHKey`, `cryptowinrt!Windows::Security::Cryptography::Core::CAsymmetricKe`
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
const auto res = CbNt::Layers::BCrypt::InvokeBCryptGenerateKeyPair(nullptr, nullptr, 0U, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptGenerateSymmetricKey`

**Kind:** `Function` | **Ordinal:** `34` | **RVA:** `0x58B0` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptgeneratesymmetrickey)

The BCryptGenerateSymmetricKey function creates a key object for use with an algorithm which uses symmetric keys, using supplied secret key data.

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`); Dynamically allocates temporary or output heap memory.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `bcrypt!ValidateBaseAlgHandle`, `bcrypt!BCryptGetProperty`, `ntdll!RtlAllocateHeap`, `bcrypt!WPP_SF_qqqdqdD`, `bcrypt!WPP_SF_sDsd`, `bcrypt!DebugTraceError`, `bcrypt!MSCryptFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (257 across corpus):** `aadcloudap!CryptoHelper::DecryptWithSessionKey`, `aadcloudap!CryptoHelper::EncryptWithSessionKey`, `adpsvc!sub_180057D04`, `adpsvc!sub_1800B6210`, `advapi32!LsapCrDecryptDataWithAES`, `advapi32!LsapCrEncryptDataWithAES`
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
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `STATUS_NOT_SUPPORTED`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`
```cpp
const auto res = CbNt::Layers::BCrypt::InvokeBCryptGenerateSymmetricKey(nullptr, nullptr, nullptr, 0U, nullptr, 0U, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptGetFipsAlgorithmMode`

**Kind:** `Function` | **Ordinal:** `35` | **RVA:** `0xE580` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptgetfipsalgorithmmode)

The BCryptGetFipsAlgorithmMode function determines whether Federal Information Processing Standard (FIPS) compliance is enabled.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `ntdll!RtlInitUnicodeString`, `ntdll!NtOpenKey`, `ntdll!NtQueryValueKey`, `ntdll!NtClose`
- **Syscall Reach:** `NtOpenKey`, `NtQueryValueKey`, `NtClose`
- **Callers (23 across corpus):** `adhsvc!sub_180002840`, `authfwcfg!sub_18000FB10`, `authfwcfg!sub_1800134F0`, `authfwcfg!sub_180032950`, `bdeui!BuisIsFipsEnabled`, `efscore!EfspDeriveKeyMimicSP80056A`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptGetFipsAlgorithmMode(std::uint8_t* pfEnabled)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pfEnabled` | `std::uint8_t*` | `out` | `8/4B` | The address of a BOOLEAN variable that receives zero if FIPS compliance is not enabled, or a nonzero value if FIPS compliance is enabled. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_DATA_ERROR`, `STATUS_INVALID_HANDLE`, `STATUS_ACCESS_DENIED`, `STATUS_TOO_LATE`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_CALLBACK_BYPASS`, `STATUS_BUFFER_TOO_SMALL`
```cpp
const auto res = CbNt::Layers::BCrypt::InvokeBCryptGetFipsAlgorithmMode(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptGetProperty`

**Kind:** `Function` | **Ordinal:** `36` | **RVA:** `0x5CF0` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptgetproperty)

The BCryptGetProperty function retrieves the value of a named property for a CNG object.

- **Internal Behavior / Modes:** Dispatches `switch (v20)` across 8 case(s) (incl. `1`, `3`, `4`, `5`, `7`, `8`); Checks flag/bitmask branch(es): `hObject & 0xF`.
- **Direct Callees:** `bcrypt!ValidateBaseAlgHandle`, `bcrypt!WPP_SF_qSqdqD`, `bcrypt!WPP_SF_sDsd`, `ntdll!wcscmp`, `bcrypt!DebugTraceError`
- **Callers (540 across corpus):** `aadcloudap!CryptoHelper::DecryptWithSessionKey`, `aadcloudap!CryptoHelper::EncryptWithSessionKey`, `adpsvc!sub_180057D04`, `advapi32!LsapCrDecryptDataWithAES`, `advapi32!LsapCrEncryptDataWithAES`, `advapi32!LsapCrGenerateHMACWithSHA512`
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
const auto res = CbNt::Layers::BCrypt::InvokeBCryptGetProperty(nullptr, L"", nullptr, 0U, &pcbResultVal, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptHash`

**Kind:** `Function` | **Ordinal:** `37` | **RVA:** `0x49C0` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcrypthash)

Performs a single cryptographic hash or Message Authentication Code (MAC) computation. This is a convenience function that wraps calls to BCryptCreateHash, BCryptHashData, BCryptFinishHash, and BCryptDestroyHash.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BCryptCreateHash`, `bcrypt!BCryptHashData`, `bcrypt!BCryptFinishHash`, `bcrypt!BCryptDestroyHash`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (71 across corpus):** `cdp!cdp::DeterministicEncryption::GetHMAC`, `certprop!DevhlprGetReaderImageNameInternal`, `clipsvc!sub_1800B4AD4`, `cryptngc!SignWithUserIdKeyHandle`, `cryptowinrt!CNgcSignMessageOperation::DoWork`, `cryptsp!CertInUseLog`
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
const auto res = CbNt::Layers::BCrypt::InvokeBCryptHash(nullptr, nullptr, 0U, nullptr, 0U, nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptHashData`

**Kind:** `Function` | **Ordinal:** `38` | **RVA:** `0x48C0` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcrypthashdata)

The BCryptHashData function appends data to an ongoing cryptographic hash or Message Authentication Code (MAC) computation.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!WPP_SF_sDsd`, `bcrypt!WPP_SF_qqdD`
- **Callers (649 across corpus):** `aadcloudap!CryptoHelper::HmacWithSessionKey`, `advapi32!CodeAuthzpComputeImageHash`, `advapi32!LsapCrGenerateHMACWithSHA512`, `advapi32!LsapGenerateHMACWithSHA512`, `apmon!MobileCompat::MobileCompatTable::GenerateHash`, `appidapi!AiComputeImageHashWithOffset`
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
const auto res = CbNt::Layers::BCrypt::InvokeBCryptHashData(nullptr, nullptr, 0U, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptImportKey`

**Kind:** `Function` | **Ordinal:** `39` | **RVA:** `0x4270` | **CC:** `stdcall` | **x86 stack:** `36B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptimportkey)

The BCryptImportKey function imports a symmetric key from a key BLOB . The BCryptImportKeyPair function is used to import a public/private key pair .

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `bcrypt!ValidateBaseAlgHandle`, `bcrypt!AllocateObjectBuffer`, `bcrypt!WPP_SF_sDsd`, `bcrypt!ValidateBaseKeyHandle`, `ntdll!wcscmp`, `bcrypt!WPP_SF_qqSqqdqdD`, `bcrypt!DebugTraceError`, `bcrypt!RouterAesKeyUnwrap`, `bcrypt!MSCryptFree`
- **Callers (29 across corpus):** `cdp!shared::SymmetricKey::Import`, `crypt32!CNG_AesKeyUnwrap`, `efscore!EfsxStreamDecryptFekInfoWithFmk`, `efscore!EfsxStreamExtractDpapiNgFileKey`, `efscore!EfsxStreamExtractFileKey`, `efscore!EfsxStreamExtractLegacyFileKey`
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
const auto res = CbNt::Layers::BCrypt::InvokeBCryptImportKey(nullptr, nullptr, L"", nullptr, nullptr, 0U, nullptr, 0U, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptImportKeyPair`

**Kind:** `Function` | **Ordinal:** `40` | **RVA:** `0xC650` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptimportkeypair)

The BCryptImportKeyPair function imports a public/private key pair from a key BLOB. The BCryptImportKey function is used to import a symmetric key.

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`); Dynamically allocates temporary or output heap memory.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `bcrypt!ValidateBaseAlgHandle`, `ntdll!RtlAllocateHeap`, `ntdll!wcscmp`, `bcrypt!VerifyRsaFullPrivateBlob`, `bcrypt!WPP_SF_sDsd`, `bcrypt!MSCryptFree`, `bcrypt!DebugTraceError`, `bcrypt!WPP_SF_qqSqqdD`, `bcrypt!ValidateBaseKeyHandle`, `bcrypt!SafeAllocaAllocateFromHeap`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (135 across corpus):** `cdp!shared::EcAsymmetricKey::Import`, `cdp!shared::RsaAsymmetricKey::Import`, `clipsvc!sub_18001D9FC`, `cloudap!GenerateKeyBindingKeyPair`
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
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_BUFFER_SIZE`, `STATUS_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_SUPPORTED`, `STATUS_NO_MEMORY`, `STATUS_BAD_KEY`, `STATUS_OBJECT_TYPE_MISMATCH`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::BCrypt::InvokeBCryptImportKeyPair(nullptr, nullptr, L"", nullptr, nullptr, 0U, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptKeyDerivation`

**Kind:** `Function` | **Ordinal:** `41` | **RVA:** `0xD800` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptkeyderivation)

The BCryptKeyDerivation function derives a key by invoking a Key Derivation Function (KDF), with all parameters explicitly being provided. It is similar in functionality to BCryptDeriveKey but directly invokes a KDF algorithm, so does not require a BCRYPT_SECRET_HANDLE value as input.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!WPP_SF_sDsd`, `bcrypt!WPP_SF_qqqDqD`, `bcrypt!DebugTraceError`
- **Callers (32 across corpus):** `cloudap!WriteCredKeyEventLog`, `cloudap!_LsaApLogonUserEx2`, `crypt32!ICM_CNGImportKem`, `crypt32!ICM_FillOssKemRecipientInfo`, `cryptowinrt!Windows::Security::Cryptography::Core::CKeyDerivatio`, `dpapisrv!DeriveStoringKey`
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
const auto res = CbNt::Layers::BCrypt::InvokeBCryptKeyDerivation(nullptr, nullptr, nullptr, 0U, &pcbResultVal, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptOpenAlgorithmProvider`

**Kind:** `Function` | **Ordinal:** `42` | **RVA:** `0x7630` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptopenalgorithmprovider)

The BCryptOpenAlgorithmProvider function loads and initializes a CNG algorithm provider. Note: Callers targeting Windows 10 and later should consider using CNG Algorithm Pseudo-handles instead of opening and closing CNG algorithm providers. See remarks of the CNG Algorithm Pseudo-handle documentation for restrictions.

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`); Dynamically allocates temporary or output heap memory; Acquires synchronization primitive(s): `AcquireSRWLockShared`; Emits ETW / TraceLogging telemetry event(s).
- **Synchronization / Locks:** `AcquireSRWLockShared`, `Interlocked Atomic`, `SRW Lock`
- **Direct Callees:** `ntdll!RtlAllocateHeap`, `ntdll!memset`, `ntdll!wcsncpy_s`, `bcrypt!LoadProviderEx`, `bcrypt!ValidateFunctionTable`, `ntdll!RtlDllShutdownInProgress`, `ntdll!RtlAcquireSRWLockShared`, `ntdll!memcmp`, `bcrypt!WPP_SF_sDsd`, `ntdll!RtlReleaseSRWLockShared`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (686 across corpus):** `aadcloudap!CryptoHelper::DecryptWithSessionKey`, `aadcloudap!CryptoHelper::EncryptWithSessionKey`, `aadcloudap!CryptoHelper::HmacWithSessionKey`, `advapi32!LsapCrDecryptDataWithAES`, `advapi32!LsapCrEncryptDataWithAES`, `advapi32!LsapDecryptUnicodeStringAes`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptOpenAlgorithmProvider(void* phAlgorithm, const wchar_t* pszAlgId, const wchar_t* pszImplementation, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `phAlgorithm` | `void*` | `out` | `8/4B` | A pointer to a BCRYPT_ALG_HANDLE variable that receives the CNG provider handle. When you have finished using this handle, release it by passing it to the BCryptCloseAlgorithmProvider function. |
| 1 | `pszAlgId` | `const wchar_t*` | `in` | `8/4B` | A pointer to a null-terminated Unicode string that identifies the requested cryptographic algorithm. This can be one of the standard CNG Algorithm Identifiers or the identifier for another registered algorithm. |
| 2 | `pszImplementation` | `const wchar_t*` | `in, opt` | `8/4B` | A pointer to a null-terminated Unicode string that identifies the specific provider to load. |
| 3 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | Flags that modify the behavior of the function. This can be zero or a combination of one or more of the following values: \| Value \| Meaning \| \|-------\|---------\| \| BCRYPT_ALG_HANDLE_HMAC_FLAG \| The provider will perform the Hash-Based Message Authentication... |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following: | Return code | Description | |-------------|-------------| | STATUS_SUCCESS | The function was successful.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_NOT_FOUND`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `STATUS_NOT_SUPPORTED`, `S_OK`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_INVALID_HANDLE`, `STATUS_HMAC_NOT_SUPPORTED`, `STATUS_INTERNAL_ERROR`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::BCrypt::InvokeBCryptOpenAlgorithmProvider(nullptr, L"", L"", 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptProcessMultiOperations`

**Kind:** `Function` | **Ordinal:** `43` | **RVA:** `0x14E70` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptprocessmultioperations)

The BCryptProcessMultiOperations function processes a sequence of operations on a multi-object state.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!ValidateBaseHashHandle`, `bcrypt!DebugTraceError`
- **Callers (1 across corpus):** `woftasks!sub_180001D44`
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
const auto res = CbNt::Layers::BCrypt::InvokeBCryptProcessMultiOperations(nullptr, 0U, nullptr, 0U, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptQueryContextConfiguration`

**Kind:** `Function` | **Ordinal:** `44` | **RVA:** `0x19640` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptquerycontextconfiguration)

[ BCryptQueryContextConfiguration is available for use in the operating systems specified in the Requirements section. It may be altered or unavailable in subsequent versions.] The BCryptQueryContextConfiguration function retrieves the current configuration for the specified CNG context.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!ValidateTableId`, `bcrypt!IoPack_Configuration_ParamBlock`, `bcrypt!SafeAllocaAllocateFromHeap`, `bcrypt!IoCallKernelDriverQueryLoop`, `bcrypt!BCryptFree`, `bcrypt!WinErrorToNtStatus`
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
const auto res = CbNt::Layers::BCrypt::InvokeBCryptQueryContextConfiguration(0U, L"", &pcbBufferVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptQueryContextFunctionConfiguration`

**Kind:** `Function` | **Ordinal:** `45` | **RVA:** `0x19820` | **CC:** `stdcall` | **x86 stack:** `24B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptquerycontextfunctionconfiguration)

[ BCryptQueryContextFunctionConfiguration is available for use in the operating systems specified in the Requirements section. It may be altered or unavailable in subsequent versions.] The BCryptQueryContextFunctionConfiguration function obtains the cryptographic function configuration information for an existing CNG context.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!ValidateTableId`, `bcrypt!ValidateInterfaceId`, `bcrypt!IoPack_Configuration_ParamBlock`, `bcrypt!SafeAllocaAllocateFromHeap`, `bcrypt!WinErrorToNtStatus`, `bcrypt!BCryptFree`, `bcrypt!IoCallKernelDriverQueryLoop`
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
const auto res = CbNt::Layers::BCrypt::InvokeBCryptQueryContextFunctionConfiguration(0U, L"", 0U, L"", &pcbBufferVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptQueryContextFunctionProperty`

**Kind:** `Function` | **Ordinal:** `46` | **RVA:** `0x19A50` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptquerycontextfunctionproperty)

The BCryptQueryContextFunctionProperty function obtains the value of a named property for a cryptographic function in an existing CNG context.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!ValidateTableId`, `bcrypt!ValidateInterfaceId`, `bcrypt!IoPack_Configuration_ParamBlock`, `bcrypt!SafeAllocaAllocateFromHeap`, `bcrypt!IoCallKernelDriverQueryLoop`, `bcrypt!IoUnpack_SG_Buffer`, `bcrypt!BCryptFree`, `bcrypt!WinErrorToNtStatus`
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
const auto res = CbNt::Layers::BCrypt::InvokeBCryptQueryContextFunctionProperty(0U, L"", 0U, L"", L"", &pcbValueVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptQueryProviderRegistration`

**Kind:** `Function` | **Ordinal:** `47` | **RVA:** `0xD1D0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptqueryproviderregistration)

The BCryptQueryProviderRegistration function retrieves information about a CNG provider.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!ValidateInterfaceId`, `bcrypt!SzString_CchLength`, `bcrypt!IoPack_Registration_ParamBlock`, `bcrypt!IoCallKernelDriverQueryLoop`, `bcrypt!IoUnpack_SG_ProviderReg`, `bcrypt!BCryptFree`, `bcrypt!WinErrorToNtStatus`, `bcrypt!SafeAllocaAllocateFromHeap`
- **Callers (1 across corpus):** `schannel!CCipherMill::FindSupportedProvider`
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
const auto res = CbNt::Layers::BCrypt::InvokeBCryptQueryProviderRegistration(L"", 0U, 0U, &pcbBufferVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptRegisterConfigChangeNotify`

**Kind:** `Function` | **Ordinal:** `48` | **RVA:** `0x19C90` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptregisterconfigchangenotify)

[ BCryptRegisterConfigChangeNotify is deprecated beginning with Windows 10.] The BCryptRegisterConfigChangeNotify(HANDLE*) function creates a user mode CNG configuration change event handler.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s).
- **Direct Callees:** `ntdll!memset`, `kernel32!GetCurrentProcess`, `kernelbase!QueryFullProcessImageNameW`, `bcrypt!_tlgWriteTemplate<...>::Write<_tlgWrapSz<...> >`, `bcrypt!BcpRegisterConfigChangeNotifyNoLogging`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `schannel!LoadSslRegistryOptions`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptRegisterConfigChangeNotify(void* pEvent)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pEvent` | `void*` | `out` | `8/4B` | The address of a HANDLE variable that receives the event handle. Use one of the Wait Functions , such as WaitForSingleObject , to determine when the event has been signaled. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_BAD_LENGTH`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_PARAMETER`, `ERROR_ACCESS_DENIED`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_NOT_SUPPORTED`, `ERROR_OBJECT_NAME_EXISTS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_INVALID_PARAMETER_2`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::BCrypt::InvokeBCryptRegisterConfigChangeNotify(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptRegisterProvider`

**Kind:** `Function` | **Ordinal:** `49` | **RVA:** `0x12BF0` | **CC:** `stdcall` | **x86 stack:** `12B`

Routine `BCryptRegisterProvider` in the CNG cryptographic primitives library (`bcrypt.dll`) registers provider; invokes `bcrypt!BcpIsValidString`, `bcrypt!BcpIsValidProviderReg`, `bcrypt!IoPack_Registration_ParamBlock`; reports status codes such as `STATUS_SUCCESS`, `STATUS_REPARSE_GLOBAL` and returns NTSTATUS.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!BcpIsValidString`, `bcrypt!BcpIsValidProviderReg`, `bcrypt!IoPack_Registration_ParamBlock`, `bcrypt!SafeAllocaAllocateFromHeap`, `bcrypt!IoCallKernelDriver`, `bcrypt!WinErrorToNtStatus`, `bcrypt!BCryptFree`
- **Callers (2 across corpus):** `pcpksp!RegisterProvider`, `plutonksp!DllRegisterServer`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptRegisterProvider(const std::uint16_t* inputWords, std::int32_t value, void* context)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputWords` | `const std::uint16_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying input words. |
| 1 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 2 | `context` | `void*` | `in, opt` | `8/4B` | Pointer (`void*`) referencing context storage. |

- **Returns:** `NTSTATUS` (check `>= 0` for success; negative `0xC000xxxx` values indicate failure).
- **Possible Error / Status Codes:** `STATUS_REPARSE_GLOBAL`, `STATUS_ABANDONED`
```cpp
const auto res = CbNt::Layers::BCrypt::InvokeBCryptRegisterProvider(nullptr, 0, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptRemoveContextFunction`

**Kind:** `Function` | **Ordinal:** `50` | **RVA:** `0x19D80` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptremovecontextfunction)

[ BCryptRemoveContextFunction is available for use in the operating systems specified in the Requirements section. It may be altered or unavailable in subsequent versions.] The BCryptRemoveContextFunction function removes a cryptographic function from the list of functions that are supported by an existing CNG context.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!ValidateTableId`, `bcrypt!ValidateInterfaceId`, `bcrypt!IoPack_Configuration_ParamBlock`, `bcrypt!SafeAllocaAllocateFromHeap`, `bcrypt!IoCallKernelDriver`, `bcrypt!WinErrorToNtStatus`, `bcrypt!BCryptFree`
- **Callers (1 across corpus):** `policymanagerprecheck!PolicyManager_PostApply`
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
const auto res = CbNt::Layers::BCrypt::InvokeBCryptRemoveContextFunction(0U, L"", 0U, L"");
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptRemoveContextFunctionProvider`

**Kind:** `Function` | **Ordinal:** `51` | **RVA:** `0x19F10` | **CC:** `stdcall` | **x86 stack:** `20B`

Routine `BCryptRemoveContextFunctionProvider` in the CNG cryptographic primitives library (`bcrypt.dll`) removes context function provider; invokes `bcrypt!ValidateTableId`, `bcrypt!ValidateInterfaceId`, `bcrypt!IoPack_Configuration_ParamBlock`; reports status codes such as `STATUS_SUCCESS` and returns NTSTATUS.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!ValidateTableId`, `bcrypt!ValidateInterfaceId`, `bcrypt!IoPack_Configuration_ParamBlock`, `bcrypt!SafeAllocaAllocateFromHeap`, `bcrypt!IoCallKernelDriver`, `bcrypt!WinErrorToNtStatus`, `bcrypt!BCryptFree`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptRemoveContextFunctionProvider(std::int32_t value, const std::uint16_t* inputWords, std::int32_t value2, std::uint16_t* outputWords, std::uint16_t* outputWords2)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `value` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value. |
| 1 | `inputWords` | `const std::uint16_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying input words. |
| 2 | `value2` | `std::int32_t` | `in` | `4/4B` | Value parameter (`std::int32_t`) specifying value2. |
| 3 | `outputWords` | `std::uint16_t*` | `out` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for output words. |
| 4 | `outputWords2` | `std::uint16_t*` | `out` | `8/4B` | Pointer to a writable UTF-16LE wide-character buffer for output words2. |

- **Returns:** `NTSTATUS` (check `>= 0` for success; negative `0xC000xxxx` values indicate failure).
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::BCrypt::InvokeBCryptRemoveContextFunctionProvider(0, nullptr, 0, nullptr, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptResolveProviders`

**Kind:** `Function` | **Ordinal:** `52` | **RVA:** `0xB160` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptresolveproviders)

The BCryptResolveProviders function obtains a collection of all of the providers that meet the specified criteria.

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`); Checks flag/bitmask branch(es): `dwFlags & 0xFFFFFFFC`; Dynamically allocates temporary or output heap memory; Acquires synchronization primitive(s): `EnterCriticalSection`.
- **Synchronization / Locks:** `EnterCriticalSection`, `Critical Section`
- **Direct Callees:** `bcrypt!WinErrorToNtStatus`, `bcrypt!IoUnpack_ProviderRefs`, `ntdll!RtlFreeHeap`, `bcrypt!SzString_CchLength`, `ntdll!memmove`, `bcrypt!IoCallKernelDriver`, `bcrypt!SafeAllocaAllocateFromHeap`, `bcrypt!BCryptFree`, `ntdll!RtlAllocateHeap`, `ntdll!NtDeviceIoControlFile`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtFreeVirtualMemory`, `NtProtectVirtualMemory`, `NtQueryDebugFilterState`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`
- **Callers (10 across corpus):** `bcrypt!BCryptEnumAlgorithms`, `bcrypt!BCryptEnumProviders`, `bcrypt!BCryptOpenAlgorithmProvider`, `bcrypt!OpenSystemPreferredAlgorithmProvider`, `keyiso!SrvCryptOpenStorageProvider`, `ncrypt!NCryptEnumStorageProviders`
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
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_FOUND`, `STATUS_REPARSE_GLOBAL`, `STATUS_ABANDONED`, `STATUS_NO_MEMORY`, `STATUS_INTERNAL_ERROR`, `STATUS_BUFFER_OVERFLOW`, `STATUS_RETURN_ADDRESS_HIJACK_ATTEMPT`, `STATUS_NOT_SUPPORTED`, `STATUS_NOT_IMPLEMENTED`, `STATUS_RESOURCE_NOT_OWNED`, `STATUS_THREAD_IS_TERMINATING`, `STATUS_ACCESS_DENIED`
```cpp
std::uint32_t pcbBufferVal{};
const auto res = CbNt::Layers::BCrypt::InvokeBCryptResolveProviders(L"", 0U, L"", L"", 0U, 0U, &pcbBufferVal, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptSecretAgreement`

**Kind:** `Function` | **Ordinal:** `53` | **RVA:** `0xF350` | **CC:** `stdcall` | **x86 stack:** `16B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptsecretagreement)

The BCryptSecretAgreement function creates a secret agreement value from a private and a public key.

- **Internal Behavior / Modes:** Reads process state from `PEB` (`NtCurrentPeb()`); Dynamically allocates temporary or output heap memory.
- **Synchronization / Locks:** `Interlocked Atomic`
- **Direct Callees:** `ntdll!RtlAllocateHeap`, `bcrypt!WPP_SF_sDsd`, `bcrypt!WPP_SF_qqqD`, `bcrypt!DebugTraceError`, `bcrypt!MSCryptFree`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (24 across corpus):** `cdp!shared::AsymmetricKey::SecretExchange`, `crypt32!ICM_CNGDefaultExportKeyAgree`, `dssenh!PerformBCryptSecretAgreement`, `efscore!EfsxStreamDeriveKekB`, `fveapi!CFveApiBase::DeriveIntermediateKeySecretAgreement`, `hmkd!CryptSecretEncrypt`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptSecretAgreement(void* hPrivKey, void* hPubKey, void* phAgreedSecret, std::uint32_t dwFlags)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `hPrivKey` | `void*` | `in` | `8/4B` | The handle of the private key to use to create the secret agreement value. This key and the hPubKey key must come from the same CNG cryptographic algorithm provider. |
| 1 | `hPubKey` | `void*` | `in` | `8/4B` | The handle of the public key to use to create the secret agreement value. This key and the hPrivKey key must come from the same CNG cryptographic algorithm provider. |
| 2 | `phAgreedSecret` | `void*` | `out` | `8/4B` | A pointer to a BCRYPT_SECRET_HANDLE that receives a handle that represents the secret agreement value. This handle must be released by passing it to the BCryptDestroySecret function when it is no longer needed. |
| 3 | `dwFlags` | `std::uint32_t` | `in` | `4/4B` | A set of flags that modify the behavior of this function. No flags are defined for this function. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_HANDLE`, `STATUS_INVALID_PARAMETER`, `STATUS_NOT_SUPPORTED`, `STATUS_NO_MEMORY`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_PROCESS_IS_TERMINATING`
```cpp
const auto res = CbNt::Layers::BCrypt::InvokeBCryptSecretAgreement(nullptr, nullptr, nullptr, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptSetAuditingInterface`

**Kind:** `Function` | **Ordinal:** `54` | **RVA:** `0x14F00` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `BCryptSetAuditingInterface` in the CNG cryptographic primitives library (`bcrypt.dll`) configures auditing interface; invokes `kernel32!GetCurrentProcess`, `kernelbase!OpenProcessToken`, `kernelbase!GetLastError`; reaches syscall(s) `NtOpenProcessToken`, `NtPrivilegeCheck` and returns NTSTATUS.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `kernel32!GetCurrentProcess`, `kernelbase!OpenProcessToken`, `kernelbase!GetLastError`, `bcrypt!WPP_SF_sDsd`, `kernelbase!PrivilegeCheck`, `bcrypt!DebugTraceError`, `kernelbase!CloseHandle`
- **Syscall Reach:** `NtOpenProcessToken`, `NtPrivilegeCheck`, `NtAllocateVirtualMemory`, `NtClose`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtSetEvent`, `NtTraceControl`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptSetAuditingInterface(const void* auditingInterface)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `auditingInterface` | `const void*` | `in` | `8/4B` | Read-only pointer (`const void*`) supplying auditing interface input data. |

- **Returns:** `NTSTATUS` (check `>= 0` for success; negative `0xC000xxxx` values indicate failure).
- **Possible Error / Status Codes:** `ERROR_ACCESS_DENIED`, `ERROR_NO_SYSTEM_RESOURCES`, `ERROR_INVALID_HANDLE`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_NOT_ENOUGH_QUOTA`, `ERROR_GEN_FAILURE`, `ERROR_BAD_IMPERSONATION_LEVEL`, `ERROR_NOACCESS`, `ERROR_INVALID_PARAMETER`, `ERROR_STACK_BUFFER_OVERRUN`, `STATUS_PRIVILEGE_NOT_HELD`, `STATUS_SUCCESS`, `STATUS_ACCESS_DENIED`, `STATUS_INSUFFICIENT_RESOURCES`, `STATUS_INVALID_HANDLE`, `STATUS_OBJECT_TYPE_MISMATCH`, `STATUS_QUOTA_EXCEEDED`, `STATUS_UNSUCCESSFUL`
```cpp
const auto res = CbNt::Layers::BCrypt::InvokeBCryptSetAuditingInterface(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptSetContextFunctionProperty`

**Kind:** `Function` | **Ordinal:** `55` | **RVA:** `0x13710` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptsetcontextfunctionproperty)

The BCryptSetContextFunctionProperty function sets the value of a named property for a cryptographic function in an existing CNG context.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!ValidateTableId`, `bcrypt!ValidateInterfaceId`, `bcrypt!IoPack_Configuration_ParamBlock`, `bcrypt!SafeAllocaAllocateFromHeap`, `bcrypt!IoCallKernelDriver`, `bcrypt!WinErrorToNtStatus`, `bcrypt!BCryptFree`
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
const auto res = CbNt::Layers::BCrypt::InvokeBCryptSetContextFunctionProperty(0U, L"", 0U, L"", L"", 0U, nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptSetProperty`

**Kind:** `Function` | **Ordinal:** `56` | **RVA:** `0xD9D0` | **CC:** `stdcall` | **x86 stack:** `20B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptsetproperty)

The BCryptSetProperty function sets the value of a named property for a CNG object.

- **Internal Behavior / Modes:** Checks flag/bitmask branch(es): `hObject & 0xF`; Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!ValidateBaseAlgHandle`, `bcrypt!ValidateBaseObjectHandle`, `bcrypt!WPP_SF_sDsd`, `bcrypt!WPP_SF_qSqdD`, `bcrypt!DebugTraceError`
- **Callers (157 across corpus):** `aadcloudap!CryptoHelper::DecryptWithSessionKey`, `aadcloudap!CryptoHelper::EncryptWithSessionKey`, `advapi32!LsapCrDecryptDataWithAES`, `advapi32!LsapCrEncryptDataWithAES`, `advapi32!LsapEncryptDataWithAES`, `appxpackaging!Appx::Packaging::EncryptionProvider::Create`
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
const auto res = CbNt::Layers::BCrypt::InvokeBCryptSetProperty(nullptr, L"", nullptr, 0U, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptSignHash`

**Kind:** `Function` | **Ordinal:** `57` | **RVA:** `0x1900` | **CC:** `stdcall` | **x86 stack:** `32B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptsignhash)

The BCryptSignHash function creates a signature over data to be signed.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!WPP_SF_qqqdqdqD`, `bcrypt!DebugTraceError`, `bcrypt!ValidateBaseKeyHandle`, `bcrypt!BCryptGetProperty`, `bcrypt!VerifyStackAvailable`, `bcrypt!ApplySignaturePadding`, `bcrypt!WPP_SF_sDsd`, `bcrypt!GetTrustedEnvironment`, `ntdll!RtlDllShutdownInProgress`, `bcrypt!_tlgCreate1Sz_wchar_t`
- **Callers (14 across corpus):** `cdp!shared::AsymmetricKey::Sign`, `certcli!fsBCryptSignHash`, `certenroll!fsBCryptSignHash`, `cryptowinrt!DoSign`, `dssenh!dssGenerateSignature`, `edgehtml!CRSASSAPKCS1Algorithm::FinishSign`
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
const auto res = CbNt::Layers::BCrypt::InvokeBCryptSignHash(nullptr, nullptr, nullptr, 0U, nullptr, 0U, &pcbResultVal, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptUnregisterConfigChangeNotify`

**Kind:** `Function` | **Ordinal:** `58` | **RVA:** `0x1A0C0` | **CC:** `stdcall` | **x86 stack:** `4B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptunregisterconfigchangenotify)

The BCryptUnregisterConfigChangeNotify(HANDLE) function removes a user mode CNG configuration change event handler that was created by using the BCryptRegisterConfigChangeNotify(HANDLE*) function.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s).
- **Direct Callees:** `ntdll!memset`, `kernel32!GetCurrentProcess`, `kernelbase!QueryFullProcessImageNameW`, `bcrypt!_tlgWriteTemplate<...>::Write<_tlgWrapSz<...> >`, `bcrypt!BcpUnregisterConfigChangeNotifyNoLogging`
- **Syscall Reach:** `NtAlertThreadByThreadIdEx`, `NtAllocateVirtualMemory`, `NtContinueEx`, `NtProtectVirtualMemory`, `NtQueryInformationToken`, `NtQueryPerformanceCounter`, `NtQueryVirtualMemory`, `NtSetInformationThread`
- **Callers (1 across corpus):** `schannel!UnloadSslRegOptions`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptUnregisterConfigChangeNotify(void* pEvent)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `pEvent` | `void*` | `in` | `8/4B` | The handle of the event to remove. This is the handle that was obtained by using the BCryptRegisterConfigChangeNotify(HANDLE*) function. |

- **Returns:** Returns a status code that indicates the success or failure of the function. Possible return codes include, but are not limited to, the following.
- **Possible Error / Status Codes:** `STATUS_SUCCESS`, `STATUS_INVALID_PARAMETER`, `STATUS_NO_MEMORY`, `ERROR_NOT_ENOUGH_MEMORY`, `ERROR_BAD_LENGTH`, `ERROR_INSUFFICIENT_BUFFER`, `ERROR_INVALID_PARAMETER`, `ERROR_ACCESS_DENIED`, `ERROR_PRIVILEGE_NOT_HELD`, `ERROR_NOT_SUPPORTED`, `ERROR_OBJECT_NAME_EXISTS`, `STATUS_INFO_LENGTH_MISMATCH`, `STATUS_BUFFER_TOO_SMALL`, `STATUS_INVALID_PARAMETER_2`, `STATUS_INVALID_CID`, `STATUS_ACCESS_DENIED`
```cpp
const auto res = CbNt::Layers::BCrypt::InvokeBCryptUnregisterConfigChangeNotify(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptUnregisterProvider`

**Kind:** `Function` | **Ordinal:** `59` | **RVA:** `0x1A1B0` | **CC:** `stdcall` | **x86 stack:** `4B`

Routine `BCryptUnregisterProvider` in the CNG cryptographic primitives library (`bcrypt.dll`) unregisters provider; invokes `bcrypt!IoPack_Registration_ParamBlock`, `bcrypt!SafeAllocaAllocateFromHeap`, `bcrypt!IoCallKernelDriver`; reports status codes such as `STATUS_SUCCESS` and returns NTSTATUS.

- **Internal Behavior / Modes:** Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!IoPack_Registration_ParamBlock`, `bcrypt!SafeAllocaAllocateFromHeap`, `bcrypt!IoCallKernelDriver`, `bcrypt!WinErrorToNtStatus`, `bcrypt!BCryptFree`
- **Callers (2 across corpus):** `pcpksp!DllUnregisterServer`, `plutonksp!DllUnregisterServer`
- **Signature:** `std::int32_t CBNT_WINAPI BCryptUnregisterProvider(const std::uint16_t* inputWords)`

| # | Parameter | Type | Dir | Size (x64/x86) | Description |
| ---: | :--- | :--- | :---: | :---: | :--- |
| 0 | `inputWords` | `const std::uint16_t*` | `in` | `8/4B` | Pointer to a null-terminated UTF-16LE wide string specifying input words. |

- **Returns:** `NTSTATUS` (check `>= 0` for success; negative `0xC000xxxx` values indicate failure).
- **Status and boundary behavior** Propagates return/error status from invoked callee(s).
```cpp
const auto res = CbNt::Layers::BCrypt::InvokeBCryptUnregisterProvider(nullptr);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```

### `bcrypt!BCryptVerifySignature`

**Kind:** `Function` | **Ordinal:** `60` | **RVA:** `0x3560` | **CC:** `stdcall` | **x86 stack:** `28B` | [Microsoft Learn](https://learn.microsoft.com/en-us/windows/win32/api/bcrypt/nf-bcrypt-bcryptverifysignature)

The BCryptVerifySignature function verifies that the specified signature matches the specified data.

- **Internal Behavior / Modes:** Emits ETW / TraceLogging telemetry event(s); Validates nullable/required pointer parameter(s) before body execution.
- **Direct Callees:** `bcrypt!ValidateBaseKeyHandle`, `bcrypt!WPP_SF_sDsd`, `ntdll!RtlDllShutdownInProgress`, `bcrypt!_tlgCreate1Sz_wchar_t`, `bcrypt!_tlgWriteAgg`, `bcrypt!VerifyStackAvailable`, `bcrypt!CheckSignaturePadding`, `bcrypt!WPP_SF_qqqdqdD`, `bcrypt!DebugTraceError`, `bcrypt!GetTrustedEnvironment`
- **Callers (64 across corpus):** `cdp!shared::AsymmetricKey::Verify`, `certcli!fsBCryptVerifySignature`, `certenroll!fsBCryptVerifySignature`, `clipsvc!sub_18008D350`, `cloudap!ScHelperVerifyMessage`, `crypt32!CNGECCVerifyEncodedSignature`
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
const auto res = CbNt::Layers::BCrypt::InvokeBCryptVerifySignature(nullptr, nullptr, nullptr, 0U, nullptr, 0U, 0U);
if (res.has_value() && (*res != 0)) { /* consume *res */ }
```
