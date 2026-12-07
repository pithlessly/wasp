#include <optional>

#include "llvm/ADT/ArrayRef.h"

#include "clang/AST/ASTConsumer.h"
#include "clang/AST/Attr.h"
#include "clang/Frontend/FrontendPluginRegistry.h"
#include "clang/Sema/Sema.h"
#include "clang/Sema/SemaDiagnostic.h"

static const char *VIRTINE_ANNOTATION_TAG = "wasp.virtine";

// handles the special virtine attribute
class VirtineAttr : public clang::ParsedAttrInfo {
 public:
  VirtineAttr() {
    static constexpr Spelling S[] = {
        {clang::ParsedAttr::AS_GNU, "virtine"},  // __attribute__((virtine))
    };
    Spellings = S;
  }

  // enforce that the declaration to which I am applied is a function
  bool diagAppertainsToDecl(
      clang::Sema &sema, const clang::ParsedAttr &attr, const clang::Decl *decl) const override {
    if (!clang::isa<clang::FunctionDecl>(decl)) {
      sema.Diag(attr.getLoc(), clang::diag::warn_attribute_wrong_decl_type_str)
          << attr << "functions";
      return false;
    }
    if (!clang::isa<clang::FunctionDecl>(decl)) {
      sema.Diag(attr.getLoc(), clang::diag::err_musttail_no_variadic) << attr;
      return false;
    }
    return true;
  }

  // behavior when I am applied to a function
  AttrHandling handleDeclAttribute(
      clang::Sema &sema, clang::Decl *decl, const clang::ParsedAttr &attr) const override {
    clang::FunctionDecl *func = clang::cast<clang::FunctionDecl>(decl);
    // lower to an annotation (which is preserved in the LLVM IR)
    auto *attr_id =
        clang::AnnotateAttr::Create(sema.Context, VIRTINE_ANNOTATION_TAG, NULL, 0, attr.getRange());
    decl->addAttr(attr_id);
    return AttributeApplied;
  }
};

static clang::ParsedAttrInfoRegistry::Add<VirtineAttr> X(
    "attribute_virtine", "mark this function as a virtine");
