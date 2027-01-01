# ローカル再検証の根拠

[検証記録（JSON）](https://github.com/28q/eezCPLibrary/blob/main/verification/local-library-checker.json) は、各検証ドライバを **Library Checker の公式テストデータでローカル実行した結果**である。オンライン提出の AC や、現在の CI が再実行したことを意味しない。

| 実行したライブラリの版 | ドライバ | 公式ケースの実行数 |
|---|---:|---:|
| [3dff0cb](https://github.com/28q/eezCPLibrary/commit/3dff0cb05db20f8ca2e1a44bc92afbd32efc73d3) とソースが一致 | 181 | 4,273 |
| [707d0c8](https://github.com/28q/eezCPLibrary/commit/707d0c8919d980f58310f9f492dd8807afe5423c) で依存が変わり、全ケースを再実行 | 4 | 116 |
| **合計** | **185** | **4,389** |

旧版では対象185本すべてを実行した。4本については新版の実行で置き換えており、二重には数えない。同じ問題を複数の実装で解く場合は別の実行と数える（問題は計151種類）。当時赤表示だった205本のうち、対象外の20本について、この記録は成功も失敗も示さない。

## 何を照合したか

- 公式データは [library-checker-problems の固定版](https://github.com/yosupo06/library-checker-problems/tree/3fa0e478c1440b8cf2c0c119a49c3bca70b1cfb8)。各入力が公式の SHA-256 と一致することを確認した。
- 3,615件は出力の SHA-256 が公式出力と一致した。残り774件は正答が一意でない場合などで、公式 SHA-256 と一致する参照出力を使い、公式チェッカーの終了コード 0 を確認した。
- 使用したコンパイラは GCC 14.2.0、各入力の候補プログラムの制限時間は60秒。コンパイルオプション、全ケース数、照合方法ごとの件数、実行した版は JSON から確認できる。オンラインジャッジと同じ制限時間での合格や、別 CPU・別ツールチェーンでの動作は保証しない。

## 更新後の表示

各ドライバとコンパイラが実際に読み込む全リポジトリ内ヘッダを、同じフラグの GCC 依存出力で旧版と新版それぞれから取得した。Pages のビルドはそのファイルとコンパイル設定を SHA-256 で照合する。依存の変更・欠落や、記録済みの include 探索先に新たなファイルができた場合、そのドライバの記録は **再検証待ち**になる。`timestamps.remote.json` にローカルの結果を混ぜない。

古くなった記録のハッシュだけを書き換えてはいけない。該当するドライバを新しい版でコンパイルし、固定した公式版の `info.toml` の**全ケース**を実行して、入力・出力を上記の方法で確認してから更新する。

## 記録の確認

リポジトリのルートから次を実行する（Python 3.11以降）。上のコマンドは現在のソースとの一致、下は公式のケース構成と入出力ハッシュの一致を確認する。どちらもテストの再実行ではない。

```sh
python3 .verify-helper/docs/status/verified_evidence.py \
  --manifest verification/local-library-checker.json --root . --output /tmp/verify-status.json

python3 .verify-helper/docs/status/audit_fixture_metadata.py \
  --manifest verification/local-library-checker.json --fixtures /path/to/library-checker-problems
```

公式版を含む Git チェックアウトがあれば、別の版がチェックアウトされていても下の確認を行える。各問題の `case_set_sha256` は、公式順序で `ケース名 + NUL + 入力SHA256 + NUL + 出力SHA256 + LF` を並べた UTF-8 バイト列の SHA-256 である。
