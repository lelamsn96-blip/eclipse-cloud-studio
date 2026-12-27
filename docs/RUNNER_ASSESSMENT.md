# Free Unreal cloud runner assessment

**Decision (2026-12-27): no qualifying always-free Unreal Engine 5 cloud runner has been verified.**

## What can be used for free now

GitHub-hosted standard runners are free and unlimited for public repositories, according to GitHub's runner documentation. They are useful for source checks, JSON validation, unit tests, task automation, and packaging metadata. They are not a substitute for an Unreal Editor workstation with a suitable GPU.

## Unreal hardware reality

Epic's current Linux development guidance recommends Ubuntu 22.04, 32 GB RAM, a GeForce 2080-class GPU, and 8 GB or more of graphics memory for smooth Unreal Engine development. This is substantially beyond what should be assumed from a standard lightweight CI runner.

## Services that are not accepted as "free-only"

A provider advertising an initial promotional compute grant is not an ongoing free tier. The studio must not connect such a provider or configure a paid GPU runner unless the user explicitly changes the budget policy. No promotional-credit or pay-as-you-go provider is enabled.

## Current decision

- Use GitHub Actions for free repository-level automation and tests.
- Keep Unreal Editor, GPU builds, and Pixel Streaming marked **not configured**.
- Revisit this task only if a provider offers a verifiable, ongoing free tier that meets the engine's practical requirements, with no payment method or automatic charges required.
- Do not claim that a source-code validation run is an Unreal build.

## Sources

- [Epic Games — Linux Development Quickstart](https://dev.epicgames.com/documentation/en-us/unreal-engine/linux-development-quickstart-for-unreal-engine)
- [Epic Games — Linux Development Requirements](https://dev.epicgames.com/documentation/unreal-engine/linux-development-requirements-for-unreal-engine?lang=en-US)
- [GitHub — GitHub-hosted runners reference](https://docs.github.com/en/actions/reference/runners/github-hosted-runners)
- [GitHub — Actions billing and usage](https://docs.github.com/en/actions/concepts/billing-and-usage)
