# Changelog

All notable changes to this project will be documented in this file.

The format is based on [Keep a Changelog](https://keepachangelog.com/en/1.1.0/),
and this project adheres to [Semantic Versioning](https://semver.org/spec/v2.0.0.html).

## [Unreleased]

### Added

- Support for linux builds (!11)

### Changed

- Migrate CI from GitLab to GitHub Actions (#14)

## [0.2.0] - 2026-06-08

### Added

- Biquad and IIR filter classes (!10)

### Fix

- header functions must be inline (!9)

## [0.1.0] - 2026-02-17

### Added

- Add N-dimensional audio class (!1)
- Add audio processor interface (!2)
- Add spatialization audio processor with passthrough and ambisonics (!3)
- Add some preliminary arithmetic functions on `NdAudio`s (!4)
- Move the minimum phase function from ITAPropagationModels (!5)
- Add interpolator and spectrum interpolation methods (!6)

### Refactor

- Improve the bump version CHANGELOG handling (!8)

### Fix

- Add check before getting IHTAUtilityLibs (!7)
