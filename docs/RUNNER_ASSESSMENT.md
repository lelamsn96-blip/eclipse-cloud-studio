# Free Unreal cloud runner assessment

**Decision (2026-12-30): no qualifying, ongoing-free Unreal Engine 5 workstation has been verified.**

The requirement is not merely a GPU notebook. ECLIPSE CLOUD STUDIO needs a private, policy-compliant environment that can run Unreal Editor or build Unreal from source, persist project data, accept remote control from a phone browser, and package Android builds. No provider checked below meets all of those conditions on a dependable, no-payment free tier.

## Official requirements baseline

Epic's current UE5 hardware guidance recommends Windows 11, 32 GB RAM, and at least 8 GB of graphics memory. Epic also notes that 12–16 CPU cores are a practical baseline for local compilation when not using distributed build acceleration. A smaller configuration may run limited tasks, but should not be represented as a verified editor workstation.

Source: https://dev.epicgames.com/documentation/unreal-engine/hardware-and-software-specifications-for-unreal-engine?lang=en-US

## Free services checked

### Google Colab

Colab does provide free GPU access, but Google explicitly says free managed runtimes prohibit remote control such as SSH shells and remote desktops, and prohibit bypassing the notebook UI to interact primarily through a web UI. These activities may be terminated without warning. GPU availability and usage limits are not guaranteed.

Decision: **not suitable** as the Unreal cloud desktop or persistent Unreal runner. It may be used only for permitted notebook-style experiments, not as a workaround for remote desktop restrictions.

Source: https://research.google.com/colaboratory/faq.html

### Paperspace Gradient Free

The official documentation lists a free-machine auto-shutdown limit of six hours, shutdown after one hour of inactivity, one free notebook at a time, and free machines that are always public. It also says Windows templates were retired and are unavailable to new users; some Linux templates are terminal-only.

Decision: **not suitable** for this project as currently specified. Public execution environments are not acceptable for private game-project work, and the documented free notebook limits do not establish a supported Unreal Editor workstation.

Source: https://docs.digitalocean.com/products/paperspace/machines/details/features/

### GitHub-hosted runners

GitHub Actions is useful for repository-level validation, scripts, unit tests, and metadata checks. It is not an interactive Unreal Editor workstation with a guaranteed suitable GPU. A green CI run must never be described as a successful Unreal build.

Source: https://docs.github.com/en/actions/reference/runners/github-hosted-runners

## Current decision

- Use GitHub Actions for free repository-level automation and tests.
- Keep Unreal Editor, GPU builds, Android packaging, and Pixel Streaming marked **not configured** until an eligible runner is verified.
- Do not connect promotional-credit or pay-as-you-go providers under the free-only policy.
- Do not use free services in ways that bypass their published restrictions.
- Do not upload private project source, credentials, or unreleased assets to public workspaces.
- Revisit only when a provider offers a sustainable free tier that meets the required hardware, privacy, remote-access, persistence, and terms-of-service requirements without payment details or automatic charges.

## What can progress without a cloud GPU

The studio can continue improving the phone dashboard, task contracts, project scaffolding, Unreal configuration templates, C++/Blueprint design documents, asset manifests, validation scripts, and Android packaging checklists. These are preparatory tasks; they do not prove that Unreal has run or that an APK exists.

## Status

- Repository validation: configured.
- Chat-driven GitHub file operations: available during an active conversation.
- Persistent background coding agent: not configured.
- Unreal-capable private cloud runner: not configured.
- Unreal Editor remote desktop: not configured.
- Android APK/AAB build: not configured.
- Pixel Streaming preview: not configured.

**Honest conclusion:** the requested combination of free-only + private + remotely controllable + Unreal-capable cloud workstation is not currently verified. Keep the system truthful and usable rather than connecting an unsuitable notebook and calling it an Unreal studio.
