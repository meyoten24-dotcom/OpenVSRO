r"""Writes copies of GCC's C++ library headers with two changes; build.py puts the folder in front of
the include path. The same as tools\gen_stl.py does for the Windows build, for the same reason: a
message handler with a bad index, iterator or pointer has to end in its catch (...).

1. The functions of the containers and iterators are not noexcept. A failed check or a fault in one
   would end the process. Destructors, moves and swap stay noexcept, so the containers still move
   their elements.
2. A failed check of _GLIBCXX_ASSERTIONS throws std::out_of_range (Fault.cpp) and does not call
   abort(), and there are more checks: the iterators of map, set and list notice that they are at
   end(). A list node has a third pointer for that, only in the end node it points to the node.

Nothing of the library is in the repository. A header without the expected text stops the build.
tests\StlChecks.cpp tests the result.
"""
import os
import re
import subprocess
import sys

STRIP = ('stl_vector.h stl_bvector.h vector.tcc stl_deque.h deque.tcc basic_string.h basic_string.tcc stl_list.h '
         'list.tcc stl_tree.h stl_map.h stl_multimap.h stl_set.h stl_multiset.h stl_iterator.h hashtable.h '
         'hashtable_policy.h unordered_map.h unordered_set.h unique_ptr.h shared_ptr.h shared_ptr_base.h').split()
NOEXCEPT = re.compile(r'[ \t]*\b(?:noexcept\b(?!\s*\()|_GLIBCXX_NOEXCEPT\b)')


def strip_noexcept(text):
    out, last = [], 0
    for m in NOEXCEPT.finditer(text):
        # The declaration the word belongs to: from the end of what is in front of it.
        start = max(text.rfind(c, 0, m.start()) for c in ';{}')
        declaration = re.sub(r'//.*|/\*.*?\*/', '', text[start + 1:m.start()], flags=re.S)
        if re.search(r'~|&&|\bswap\b|\b_M_swap|\bwhat\(|operator\(\)', declaration):
            continue
        out.append(text[last:m.start()])
        last = m.end()
    out.append(text[last:])
    return ''.join(out)


def replace(text, old, new, count):
    n = text.count(old)
    if n != count:
        raise SystemExit('gen_stl.py: %d times instead of %d: %s' % (n, count, old))
    return text.replace(old, new)


def convert(name, text):
    if name == 'c++config.h':
        return re.sub(r'# define _GLIBCXX_ASSERT_FAIL\(_Condition\)\s*\\\n.*\\\n.*\n',
                      '# define _GLIBCXX_ASSERT_FAIL(_Condition) std::__bs_check_failed(#_Condition)\n', text
                      ).replace('  extern "C++" _GLIBCXX_NORETURN\n',
                                '  extern "C++" _GLIBCXX_NORETURN void __bs_check_failed(const char*);\n'
                                '  extern "C++" _GLIBCXX_NORETURN\n', 1)
    text = strip_noexcept(text)
    if name == 'stl_tree.h':
        text = replace(text, '  template<typename _Tp>\n    struct _Rb_tree_iterator\n',
                       '''  // end(): the header node. It is red and is the parent of its parent; the root is black.
  inline bool
  __bs_tree_end(const _Rb_tree_node_base* __x)
  {
    return __x->_M_color == _S_red
      && (!__x->_M_parent || __x->_M_parent->_M_parent == __x);
  }

  template<typename _Tp>
    struct _Rb_tree_iterator
''', 1)
        check = '__glibcxx_assert(!__bs_tree_end(_M_node)); '
        text = replace(text, '{ return *static_cast<_Link_type>(_M_node)->_M_valptr(); }',
                       '{ %sreturn *static_cast<_Link_type>(_M_node)->_M_valptr(); }' % check, 2)
        text = replace(text, '{ return static_cast<_Link_type> (_M_node)->_M_valptr(); }',
                       '{ %sreturn static_cast<_Link_type> (_M_node)->_M_valptr(); }' % check, 1)
        text = replace(text, '{ return static_cast<_Link_type>(_M_node)->_M_valptr(); }',
                       '{ %sreturn static_cast<_Link_type>(_M_node)->_M_valptr(); }' % check, 1)
        text = replace(text, '\t_M_node = _Rb_tree_increment(_M_node);',
                       '\t%s_M_node = _Rb_tree_increment(_M_node);' % check, 4)
        text = replace(text, '\t_M_node = _Rb_tree_decrement(_M_node);\n',
                       '\t_M_node = _Rb_tree_decrement(_M_node); %s\n' % check, 4)
    if name == 'stl_iterator.h':
        # The iterators of vector and string that begin() and end() return know their container. A
        # step out of it and the use of end() fail. An iterator that is not in its container (the
        # elements went to another one with swap or a move) is not checked.
        start = text.index('    class __normal_iterator')
        end = text.index('  // Note: In what follows', start)
        it = text[start:end]
        it = replace(it, '      _Iterator _M_current;\n', '''      _Iterator _M_current;
      const _Container* _M_owner = nullptr;

      static constexpr bool
      __bs_in(const _Container* __o, const _Iterator& __p)
      { return __p >= __o->data() && __p <= __o->data() + __o->size(); }

      constexpr void
      __bs_step(const _Iterator& __p) const
      {
        if constexpr (requires { __p <= _M_owner->data() + _M_owner->capacity(); })
          if (_M_owner)
            __glibcxx_assert(!__bs_in(_M_owner, _M_current) || __bs_in(_M_owner, __p));
      }

      constexpr void
      __bs_use() const
      {
        if constexpr (requires { _M_current <= _M_owner->data() + _M_owner->capacity(); })
          if (_M_owner)
            __glibcxx_assert(_M_current != _Iterator()
                             && (_M_current < _M_owner->data() + _M_owner->size()
                                 || _M_current > _M_owner->data() + _M_owner->capacity()));
      }

      template<typename, typename> friend class __normal_iterator;
''', 1)
        it = replace(it, '      // Allow iterator to const_iterator conversion\n', '''      constexpr
      __normal_iterator(const _Iterator& __i, const _Container* __o)
      : _M_current(__i), _M_owner(__o) { }

      // Allow iterator to const_iterator conversion
''', 1)
        it = replace(it, ': _M_current(__i.base()) { }', ': _M_current(__i.base()), _M_owner(__i._M_owner) { }', 1)
        it = replace(it, '{ return *_M_current; }', '{ __bs_use(); return *_M_current; }', 1)
        it = replace(it, '      { return _M_current; }\n\n      _GLIBCXX20_CONSTEXPR\n      __normal_iterator&\n      operator++()',
                     '      { __bs_use(); return _M_current; }\n\n      _GLIBCXX20_CONSTEXPR\n      __normal_iterator&\n      operator++()', 1)
        it = replace(it, '\t++_M_current;', '\t__bs_step(_M_current + 1);\n\t++_M_current;', 1)
        it = replace(it, '\t--_M_current;', '\t__bs_step(_M_current - 1);\n\t--_M_current;', 1)
        it = replace(it, '{ return __normal_iterator(_M_current++); }',
                     '{ __bs_step(_M_current + 1); return __normal_iterator(_M_current++, _M_owner); }', 1)
        it = replace(it, '{ return __normal_iterator(_M_current--); }',
                     '{ __bs_step(_M_current - 1); return __normal_iterator(_M_current--, _M_owner); }', 1)
        it = replace(it, '{ _M_current += __n;', '{ __bs_step(_M_current + __n); _M_current += __n;', 1)
        it = replace(it, '{ _M_current -= __n;', '{ __bs_step(_M_current - __n); _M_current -= __n;', 1)
        it = replace(it, '{ return __normal_iterator(_M_current + __n); }',
                     '{ __bs_step(_M_current + __n); return __normal_iterator(_M_current + __n, _M_owner); }', 1)
        it = replace(it, '{ return __normal_iterator(_M_current - __n); }',
                     '{ __bs_step(_M_current - __n); return __normal_iterator(_M_current - __n, _M_owner); }', 1)
        text = text[:start] + it + text[end:]
    if name == 'stl_vector.h':
        text, n = re.subn(r'iterator\((this->_M_impl\._M_(?:start|finish))\); \}', r'iterator(\1, this); }', text)
        if n != 6:
            raise SystemExit('gen_stl.py: the iterators of stl_vector.h (%d)' % n)
    if name == 'basic_string.h':
        text, n = re.subn(r'\{ return ((?:const_)?iterator)\((_M_data\(\)(?: \+ this->size\(\))?)\); \}', r'{ return \1(\2, this); }', text)
        if n < 4:
            raise SystemExit('gen_stl.py: the iterators of basic_string.h (%d)' % n)
    if name == 'hashtable_policy.h':
        # end() of a hash container is NULL. A use of it would be a fault anyway, but one at an
        # address the compiler knows, which it does not connect with a catch in the same function.
        text = replace(text, '{ return this->_M_cur->_M_v(); }',
                       '{ __glibcxx_assert(this->_M_cur); return this->_M_cur->_M_v(); }', 4)
        text = replace(text, '{ return this->_M_cur->_M_valptr(); }',
                       '{ __glibcxx_assert(this->_M_cur); return this->_M_cur->_M_valptr(); }', 4)
        text = replace(text, '      { _M_cur = _M_cur->_M_next(); }',
                       '      { __glibcxx_assert(_M_cur); _M_cur = _M_cur->_M_next(); }', 1)
    if name == 'stl_list.h':
        text = replace(text, '      _List_node_base* _M_prev;\n',
                       '      _List_node_base* _M_prev;\n      _List_node_base* _M_end;\n', 1)
        text = replace(text, ': _List_node_base{ __x._M_next, __x._M_prev }',
                       ': _List_node_base{ __x._M_next, __x._M_prev, this }', 1)
        text = replace(text, '      { _M_init(); }\n', '      { _M_init(); this->_M_end = this; }\n', 1)
        text, n = re.subn(r'(_M_create_node\(_Args&&\.\.\. __args\)\n\t\{\n\t  auto __p = this->_M_get_node\(\);\n)',
                          r'\1\t  __p->_M_end = nullptr;\n', text)
        if n != 1:
            raise SystemExit('gen_stl.py: _M_create_node of stl_list.h')
        check = '__glibcxx_assert(_M_node->_M_end != _M_node); '
        text, n = re.subn(r'\{ (return \*?static_cast<_Node\*>\(_M_node\)->_M_valptr\(\);)', r'{ %s\1' % check, text)
        text = replace(text, '\t_M_node = _M_node->_M_next;', '\t%s_M_node = _M_node->_M_next;' % check, 4)
        text = replace(text, '\t_M_node = _M_node->_M_prev;\n', '\t_M_node = _M_node->_M_prev; %s\n' % check, 4)
        if n != 4:
            raise SystemExit('gen_stl.py: the iterators of stl_list.h (%d)' % n)
        text = replace(text, '      _M_erase(iterator __position)\n      {\n',
                       '      _M_erase(iterator __position)\n      {\n'
                       '\t__glibcxx_assert(__position._M_node->_M_end != __position._M_node);\n', 1)
    return text


def main():
    cxx, out = sys.argv[1:3]
    macros = subprocess.run([cxx, '-x', 'c++', '-E', '-v', '/dev/null'], capture_output=True, text=True).stderr
    paths = re.findall(r'^ (/\S+)$', macros, re.M)
    os.makedirs(out + '/bits', exist_ok=True)
    for name in STRIP + ['c++config.h']:
        source = next(p for p in (d + '/bits/' + name for d in paths) if os.path.exists(p))
        text = convert(name, open(source).read())
        target = out + '/bits/' + name
        if not os.path.exists(target) or open(target).read() != text:
            open(target, 'w').write(text)


main()
