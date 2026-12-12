//===--- ObjCProtocolClass.h - The ObjC runtime's Protocol class -*- C++ -*-===//
//
// This source file is part of the Swift.org open source project
//
// Copyright (c) 2026 Apple Inc. and the Swift project authors
// Licensed under Apache License v2.0 with Runtime Library Exception
//
// See https://swift.org/LICENSE.txt for license information
// See https://swift.org/CONTRIBUTORS.txt for the list of Swift project authors
//
//===----------------------------------------------------------------------===//
//
// Harmony: one answer to "is this the Objective-C runtime's Protocol class?",
// for the four places that offer or check the conversion from a single @objc
// protocol's metatype to it (CSSimplify, CSApply, SILGenPoly, SILVerifier).
// Its own header so that it does not rebuild every user of Decl.h.
//
//===----------------------------------------------------------------------===//

#ifndef SWIFT_AST_OBJCPROTOCOLCLASS_H
#define SWIFT_AST_OBJCPROTOCOLCLASS_H

namespace swift {

class ClassDecl;

/// Whether \p classDecl is the Objective-C runtime's `Protocol` class, the
/// type `Greeter.self` converts to for an @objc protocol `Greeter`. On Apple
/// it is `ObjectiveC.Protocol`; the ClangImporter makes it beside NSObject,
/// which under WinObjC is Foundation's (Decl.cpp has the detail).
bool isObjCProtocolClass(const ClassDecl *classDecl);

} // end namespace swift

#endif // SWIFT_AST_OBJCPROTOCOLCLASS_H
