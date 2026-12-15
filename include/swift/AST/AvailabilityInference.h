//===--- AvailabilityInference.h - Swift Availability Utilities -*- C++ -*-===//
//
// This source file is part of the Swift.org open source project
//
// Copyright (c) 2014 - 2025 Apple Inc. and the Swift project authors
// Licensed under Apache License v2.0 with Runtime Library Exception
//
// See https://swift.org/LICENSE.txt for license information
// See https://swift.org/CONTRIBUTORS.txt for the list of Swift project authors
//
//===----------------------------------------------------------------------===//
//
// This file defines utilities for computing declaration availability.
//
//===----------------------------------------------------------------------===//

#ifndef SWIFT_AST_AVAILABILITY_INFERENCE_H
#define SWIFT_AST_AVAILABILITY_INFERENCE_H

#include "swift/AST/AvailabilityRange.h"
#include "swift/AST/Type.h"
#include "llvm/Support/VersionTuple.h"
#include <optional>

namespace swift {
class ASTContext;
class AvailabilityDomain;
class Decl;
class SemanticAvailableAttr;
enum class PlatformKind : uint8_t;

class AvailabilityInference {
public:
  /// Infers the common availability required to access an array of
  /// declarations and adds attributes reflecting that availability
  /// to ToDecl.
  static void
  applyInferredAvailableAttrs(Decl *ToDecl,
                              ArrayRef<const Decl *> InferredFromDecls);

  static AvailabilityRange inferForType(Type t);

  /// Returns the range of platform versions in which the decl is available.
  static AvailabilityRange availableRange(const Decl *D);

  /// Returns the context for which the declaration
  /// is annotated as available, or None if the declaration
  /// has no availability annotation.
  static std::optional<AvailabilityRange>
  annotatedAvailableRange(const Decl *D);

  static AvailabilityRange annotatedAvailableRangeForAttr(
      const Decl *D, const AbstractSpecializeAttr *attr, ASTContext &ctx);

  /// WinCatalyst identity (-wincatalyst-identity): is \p D declared in a
  /// module of the Swift runtime, i.e. a Swift module loaded from the
  /// toolchain's resource directory (`Swift`, `_Concurrency`,
  /// `Synchronization`, `_StringProcessing`, `Observation`, `Distributed`,
  /// ...)? Those modules were compiled for the codegen triple and ship with
  /// this compiler, so the runtime that runs the code is always theirs and
  /// always the newest. Their platform `@available` / `@backDeployed`
  /// attributes are therefore read as on that triple, never against the
  /// identity's platform and floor, which only govern the consumer's own
  /// source and the framework surface (Foundation, UIKit, AppKit, ...).
  /// Always false without the identity.
  static bool isWinCatalystSwiftRuntimeDecl(const Decl *D);

  /// Whether \p attr, attached to \p D, is active in this compilation: the
  /// attribute's own `isActive`, except that a platform attribute of a Swift
  /// runtime declaration under the WinCatalyst identity is active only if its
  /// platform is the codegen triple's (see isWinCatalystSwiftRuntimeDecl).
  static bool isActiveForDecl(const SemanticAvailableAttr &attr,
                              const Decl *D);

  /// Whether \p platform is active for the codegen triple, ignoring the
  /// WinCatalyst identity's platform override (`isPlatformActive` without
  /// it). Defined in PlatformKindUtils.cpp beside `isPlatformActive`; declared
  /// here because PlatformKindUtils.h is reached from Attr.h by nearly every
  /// translation unit.
  static bool isPlatformActiveForCodegenTarget(PlatformKind platform,
                                               const ASTContext &ctx);
};

} // end namespace swift

#endif
