# Locked Rust dependencies for Telegram Desktop v7.5.1

Build-only backport of Telegram Desktop commit
[95af70e](https://github.com/telegramdesktop/tdesktop/commit/95af70e20d714fc2b6dd93b2d7427db0825a9669).
The manifest and lock are unmodified from
[desktop-app/patches c2ad9cf](https://github.com/desktop-app/patches/tree/c2ad9cf4cd6dcc0f91178516262f28b1d2c692b1/tdesktop_rust).
The small wallet patch is the addition to `wallet-engine.patch` from
[0e5ab3b](https://github.com/desktop-app/patches/commit/0e5ab3b376adce47b88d9f072d0723b30d7d20c6).
The pinned Wallet Engine and other source revisions, and all unrelated v7.5.1 patches, remain unchanged.
This lets Cargo reuse the upstream locked Serde release instead of trying to resolve the yanked version anew.
When updating the base tag, check whether it already includes the upstream lock and remove this backport if so.
