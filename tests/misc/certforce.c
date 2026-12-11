/* certforce.c: CertCloseStore(CERT_CLOSE_STORE_FORCE_FLAG) on a memory store while a certificate context from it is
 * still referenced, then the context released, as Adobe Acrobat does at exit. Wine 11.20 aborted with
 * "Assertion failed: !context->ref" (crypt32 context.c), exit code 3. Prints PASS when the process survives. */
#include <windows.h>
#include <wincrypt.h>
#include <stdio.h>

/* A minimal self-signed certificate (DER), any valid one works. */
static BYTE *make_cert(DWORD *size)
{
    HCRYPTPROV prov; HCRYPTKEY key; CERT_NAME_BLOB name = {0}; PCCERT_CONTEXT c; BYTE *out;
    CryptAcquireContextA(&prov, NULL, NULL, PROV_RSA_FULL, CRYPT_VERIFYCONTEXT);
    CryptGenKey(prov, AT_SIGNATURE, 0, &key);
    CertStrToNameA(X509_ASN_ENCODING, "CN=certforce", 0, NULL, NULL, &name.cbData, NULL);
    name.pbData = malloc(name.cbData);
    CertStrToNameA(X509_ASN_ENCODING, "CN=certforce", 0, NULL, name.pbData, &name.cbData, NULL);
    c = CertCreateSelfSignCertificate(prov, &name, 0, NULL, NULL, NULL, NULL, NULL);
    if (!c) { printf("FAIL make cert %lu\n", GetLastError()); exit(1); }
    *size = c->cbCertEncoded; out = malloc(*size); memcpy(out, c->pbCertEncoded, *size);
    CertFreeCertificateContext(c);
    return out;
}

int main(void)
{
    DWORD size; BYTE *der = make_cert(&size);
    int i;
    for (i = 0; i < 3; i++)
    {
        HCERTSTORE store = CertOpenStore(CERT_STORE_PROV_MEMORY, 0, 0, 0, NULL);
        PCCERT_CONTEXT ctx = NULL, kept;
        BOOL ok;
        CertAddEncodedCertificateToStore(store, X509_ASN_ENCODING, der, size, CERT_STORE_ADD_ALWAYS, &ctx);
        kept = CertDuplicateCertificateContext(ctx);
        CertFreeCertificateContext(ctx);
        ok = CertCloseStore(store, CERT_CLOSE_STORE_FORCE_FLAG);
        printf("round %d: forced close %s\n", i, ok ? "TRUE" : "FALSE");
        CertFreeCertificateContext(kept);
    }
    printf("PASS process survived\n");
    return 0;
}
