# Lecture / écriture de fichiers DBC 1.12 (WDBC). Les lignes sont des listes d'entiers 32 bits non signés ;
# les chaînes sont des décalages dans le bloc de chaînes (st, gs et add pour les lire et en ajouter).
import struct


class DBC:
    def __init__(self, path_or_bytes):
        d = open(path_or_bytes, 'rb').read() if isinstance(path_or_bytes, str) else path_or_bytes
        assert d[:4] == b'WDBC', 'pas un DBC'
        n, self.f, self.rs, ss = struct.unpack('<4I', d[4:20])
        assert self.rs == self.f * 4
        self.rows = [list(struct.unpack_from('<%dI' % self.f, d, 20 + i * self.rs)) for i in range(n)]
        self.st = bytearray(d[20 + n * self.rs:20 + n * self.rs + ss])
        self._cache = {}

    def gs(self, off):
        """chaîne au décalage off"""
        e = self.st.index(b'\0', off)
        return self.st[off:e].decode('utf-8', 'replace')

    def add(self, s):
        """ajoute une chaîne (réutilise une chaîne identique déjà ajoutée) et rend son décalage"""
        if not s:
            return 0
        if s in self._cache:
            return self._cache[s]
        o = len(self.st)
        self.st += s.encode('utf-8') + b'\0'
        self._cache[s] = o
        return o

    def by_id(self):
        return {r[0]: r for r in self.rows}

    def put(self, row):
        """remplace la ligne de même identifiant ou l'ajoute à la fin"""
        assert len(row) == self.f
        for i, r in enumerate(self.rows):
            if r[0] == row[0]:
                self.rows[i] = row
                return
        self.rows.append(row)

    def bytes(self):
        out = bytearray(b'WDBC' + struct.pack('<4I', len(self.rows), self.f, self.rs, len(self.st)))
        for r in self.rows:
            out += struct.pack('<%dI' % self.f, *[v & 0xffffffff for v in r])
        return bytes(out + self.st)

    def save(self, path):
        open(path, 'wb').write(self.bytes())


def fbits(v):
    return struct.unpack('<I', struct.pack('<f', float(v)))[0]


def ffloat(u):
    return struct.unpack('<f', struct.pack('<I', u & 0xffffffff))[0]


def sint(u):
    return u - (1 << 32) if u >= 1 << 31 else u
